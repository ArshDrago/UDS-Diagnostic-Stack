import can
import time

def uds_client_task():
    """A multi-step diagnostic task."""
    
    try:
        bus = can.interface.Bus(channel='vcan0', interface='socketcan')

        # --- Step 1: Request Extended Diagnostic Session ---
        print("Step 1: Requesting Extended Diagnostic Session...")
        request_data = [0x02, 0x10, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00]
        request_msg = can.Message(arbitration_id=0x7E0, data=request_data)
        bus.send(request_msg)

        response_msg = bus.recv(timeout=1.0)
        if response_msg and response_msg.arbitration_id == 0x7E8 and response_msg.data[1] == 0x50:
            print("<- Received positive response for session control. Proceeding.")
        else:
            print("Error: Did not receive positive response for session control. Aborting.")
            return

        # Wait a very small amount of time, as a real tester would
        time.sleep(0.1)

        # --- Step 2: Request VIN ---
        print("\nStep 2: Requesting VIN (DID $F190)...")
        # PCI (3 bytes), SID (22), DID (F190)
        request_data = [0x03, 0x22, 0xF1, 0x90, 0x00, 0x00, 0x00, 0x00]
        request_msg = can.Message(arbitration_id=0x7E0, data=request_data)
        bus.send(request_msg)

        response_msg = bus.recv(timeout=1.0)
        if response_msg and response_msg.arbitration_id == 0x7E8 and response_msg.data[1] == 0x62:
            vin_part = "".join(chr(b) for b in response_msg.data[4:8])
            print(f"<- Received VIN response. Partial VIN: {vin_part}")
        else:
            print("Error: Did not receive expected VIN response.")

    except can.CanError as e:
        print(f"Error: {e}")
    finally:
        if 'bus' in locals():
            bus.shutdown()

if __name__ == "__main__":
    uds_client_task()