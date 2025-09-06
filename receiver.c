#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>

#include <linux/can.h>
#include <linux/can/raw.h>

#define UDS_REQUEST_ID  0x7E0
#define UDS_RESPONSE_ID 0x7E8

void parse_uds_frame(int socket, struct can_frame* frame);
void send_positive_response(int socket, unsigned char sid, unsigned char sub_function);
void send_vin_response(int socket);

int main() {
    int s;
    struct sockaddr_can addr;
    struct ifreq ifr;
    struct can_frame frame;

    if ((s = socket(PF_CAN, SOCK_RAW, CAN_RAW)) < 0) {
        perror("Socket");
        return 1;
    }

    strcpy(ifr.ifr_name, "vcan0");
    if (ioctl(s, SIOCGIFINDEX, &ifr) < 0) {
        perror("ioctl");
        close(s);
        return 1;
    }

    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;

    if (bind(s, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Bind");
        close(s);
        return 1;
    }

    printf("ECU is running and listening for UDS requests...\n");

    while(1) {
        ssize_t nbytes = read(s, &frame, sizeof(struct can_frame));

        if (nbytes < 0) {
            perror("Read");
            continue;
        }

        // Use CAN_SFF_MASK to ignore error flags and check only the 11-bit ID
        if ((frame.can_id & CAN_SFF_MASK) == UDS_REQUEST_ID) {
            parse_uds_frame(s, &frame);
        }
    }

    close(s);
    return 0;
}

void parse_uds_frame(int socket, struct can_frame* frame) {
    unsigned char sid = frame->data[1];

    printf("Received UDS Frame! ID: 0x%X\n", frame->can_id & CAN_SFF_MASK);

    if (sid == 0x10) {
        unsigned char sub_function = frame->data[2];
        if (sub_function == 0x03) {
            printf(" -> Parsed Request: Enter Extended Diagnostic Session ($10 $03)\n");
            send_positive_response(socket, sid, sub_function);
        }
    } else if (sid == 0x22) {
        unsigned char did_high_byte = frame->data[2];
        unsigned char did_low_byte = frame->data[3];
        if (did_high_byte == 0xF1 && did_low_byte == 0x90) {
            printf(" -> Parsed Request: Read VIN ($22 $F190)\n");
            send_vin_response(socket);
        }
    }
    printf("--------------------------------------------------\n");
}

void send_positive_response(int socket, unsigned char sid, unsigned char sub_function) {
    struct can_frame response_frame;
    response_frame.can_id = UDS_RESPONSE_ID;
    response_frame.can_dlc = 8;
    response_frame.data[0] = 0x02;
    response_frame.data[1] = sid + 0x40;
    response_frame.data[2] = sub_function;
    for (int i = 3; i < 8; i++) { response_frame.data[i] = 0x00; }

    if (write(socket, &response_frame, sizeof(struct can_frame)) != sizeof(struct can_frame)) {
        perror("Write");
    } else {
        printf(" <- Sent Positive Response for SID 0x%02X\n", sid);
    }
}

void send_vin_response(int socket) {
    struct can_frame response_frame;
    response_frame.can_id = UDS_RESPONSE_ID;
    response_frame.can_dlc = 8;
    char vin[] = "GEMINI-AUTO-2025"; 
    response_frame.data[0] = 0x10;
    response_frame.data[1] = 0x22 + 0x40;
    response_frame.data[2] = 0xF1;
    response_frame.data[3] = 0x90;
    response_frame.data[4] = vin[0];
    response_frame.data[5] = vin[1];
    response_frame.data[6] = vin[2];
    response_frame.data[7] = vin[3];

    if (write(socket, &response_frame, sizeof(struct can_frame)) != sizeof(struct can_frame)) {
        perror("Write VIN Response");
    } else {
        printf(" <- Sent VIN Response\n");
    }
}