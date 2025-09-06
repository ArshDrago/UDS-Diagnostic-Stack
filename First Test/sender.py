import can

def send_one_frame():
    """Sends a single, hardcoded CAN frame."""
    
    try:
        # Use the 'socketcan' interface with the 'vcan0' channel
        bus = can.interface.Bus(channel='vcan0', interface='socketcan')
        
        # Create a CAN message
        # Arbitration ID: 0x123 (a random choice for this example)
        # Data: A classic "hello world" pattern in hex
        # is_extended_id: False for standard 11-bit IDs
        msg = can.Message(
            arbitration_id=0x123,
            data=[0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED, 0xFA, 0xCE],
            is_extended_id=False
        )
        
        # Send the message
        bus.send(msg)
        
        print(f"Message sent on {bus.channel_info}")
        print(f" -> ID: {hex(msg.arbitration_id)}, Data: {msg.data.hex().upper()}")

    except can.CanError as e:
        print(f"Error sending message: {e}")
    finally:
        # Good practice to shut down the bus
        if 'bus' in locals():
            bus.shutdown()

if __name__ == "__main__":
    send_one_frame()