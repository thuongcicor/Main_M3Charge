# -- coding: utf-8 --
"""'Short description

This is a script Update and Delete Firmware for M3CRG Charge
Usage:
    SerialHex.py -o <operation> -f <firmware> -s <serfial>
Example:
    SerialHex.py -o Update -f Charge_v0.0.0.5-PROD_sn0x00.hex -s C000000001 
    SerialHex.py -o Delete -f Charge_v0.0.0.5-PROD_sn0x00.hex -s C000000001 
Options:
    -o <operation>      Update or Delete
    -f <firmware>       Firmware Original
    -s <bitrate>        Serial number Cxxxxxxxxx

:author: thuongnn
:copyright: CicorVietNam
"""
import functools
import argparse
import signal
import sys
import os

# input_file = "Charge_v0.0.0.5-PROD_sn0x12345678.hex"

def hexstr_to_ascii_bytes(serialstr):
    serial = int(serialstr[1:])
    """Convert string to ASCII bytes (e.g., 0xAB01CDEF -> [ord('A'), ord('B'), ...])"""
    return [ord(c) for c in str(serial)]

def hexstr_to_little_endian_bytes(serialstr):
    val = int(serialstr[1:])
    """Convert hex string to little-endian byte list (0xAB01CDEF -> [0xEF, 0xCD, 0x01, 0xAB])"""
    return [(val >> (8 * i)) & 0xFF for i in range(4)]

def parse_hex_line(line):
    """Parse a single Intel HEX line into components."""
    byte_count = int(line[1:3], 16)
    address = int(line[3:7], 16)
    record_type = int(line[7:9], 16)
    data = [int(line[i:i+2], 16) for i in range(9, 9 + byte_count * 2, 2)]

    return byte_count, address, record_type, data

def compute_checksum(byte_count, address, record_type, data):
    """Compute Intel HEX line checksum."""
    checksum = byte_count + ((address >> 8) & 0xFF) + (address & 0xFF) + record_type
    checksum += sum(data)
    checksum = ((~checksum + 1) & 0xFF)
    return checksum

def update_serial_in_hex(input_file, new_serial_hex):
    ascii_bytes = hexstr_to_ascii_bytes(new_serial_hex)
    raw_bytes = hexstr_to_little_endian_bytes(new_serial_hex)

    output_lines = []
    arraydata = [0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF]
    next_data = False

    try:
        with open(input_file, 'r') as f:
            for line in f:
                if not line.startswith(":"):
                    output_lines.append(line)
                    continue

                byte_count, address, record_type, data = parse_hex_line(line)
                if not functools.reduce(lambda x, y : x and y, map(lambda p, q: p == q,data,arraydata), True):
                    if address == 0xC610:
                        for i in range(14):
                            data[i + 2] = 0x00 
                        startIndex1 = len(ascii_bytes) + 2
                        new_data = data[0:2] + ascii_bytes + data[startIndex1:byte_count]
                        new_checksum = compute_checksum(byte_count, address, record_type, new_data)
                        data_str = ''.join(f"{b:02X}" for b in new_data)
                        line = f":{byte_count:02X}{address:04X}{record_type:02X}{data_str}{new_checksum:02X}\n"
                    elif address == 0xC620:
                        for i in range(8):
                            data[i + 8] = 0x00 
                        startIndex2 = len(raw_bytes) + 8
                        new_data = data[0:8] + raw_bytes + data[startIndex2:byte_count]
                        new_checksum = compute_checksum(byte_count, address, record_type, new_data)
                        data_str = ''.join(f"{b:02X}" for b in new_data)
                        line = f":{byte_count:02X}{address:04X}{record_type:02X}{data_str}{new_checksum:02X}\n"
                    elif address == 0xC630:
                        for i in range(8):
                            data[i + 8] = 0x00 
                        startIndex3 = len(ascii_bytes) + 8
                        if startIndex3 < byte_count:
                            new_data = data[0:8] + ascii_bytes + data[startIndex3:byte_count]
                        elif startIndex3 == byte_count:
                            new_data = data[0:8] + ascii_bytes
                        else:
                            new_data = data[0:8] + ascii_bytes[0:8]
                            next_data = True

                        new_checksum = compute_checksum(byte_count, address, record_type, new_data)
                        data_str = ''.join(f"{b:02X}" for b in new_data)
                        line = f":{byte_count:02X}{address:04X}{record_type:02X}{data_str}{new_checksum:02X}\n"
                    elif address == 0xC640:
                        for i in range(16):
                            new_data[i] = 0x00 
                        if next_data == True:
                            new_data = ascii_bytes[8:] + data[startIndex3 - 16:byte_count]
                        new_checksum = compute_checksum(byte_count, address, record_type, new_data)
                        data_str = ''.join(f"{b:02X}" for b in new_data)
                        line = f":{byte_count:02X}{address:04X}{record_type:02X}{data_str}{new_checksum:02X}\n"
                output_lines.append(line)

        output_file = f"{input_file.rsplit('sn', 1)[0]}{new_serial_hex.upper()}.hex"
        with open(output_file, 'w') as f:
            f.writelines(output_lines)

        return output_file
    except FileNotFoundError:
        pass
    # print(f"Updated HEX written to: {output_file}")

def delete_serial_in_hex(input_file, new_serial_hex):

    output_file = f"{input_file.rsplit('sn', 1)[0]}{new_serial_hex.upper()}.hex"
    # Get the absolute path of a file
    file_path = os.path.abspath(output_file)
    if os.path.exists(file_path):
        os.remove(file_path)
        return(output_file)
    # else:
    #     return False

def signal_handler(signal, frame):
    sys.exit(0)

def get_command_line_arguments():
    # SerialHex.py -o <operation> -f <firmware> -s <serial>
    parser = argparse.ArgumentParser(description='This is a script Update and Delete Firmware for M3CRG Charge')
    parser.add_argument('-o', action='store', dest='toOperation', required=True, help='Update or Delete parammeter for module')
    parser.add_argument('-f', action='store', dest='toFirmware', required=True, help='Firmware input for Charge MCU from Integer')
    parser.add_argument('-s', action='store', dest='toSerialnumber', required=True, help='Serial input for Update for Delete')
    
    return parser.parse_args()

def main():
    # Handle Ctrl+C interrupt
    signal.signal(signal.SIGINT, signal_handler)

    arguments = get_command_line_arguments()
    if arguments.toOperation:
        if (arguments.toOperation == "Update"):
            print(update_serial_in_hex(arguments.toFirmware, arguments.toSerialnumber), end='')
        elif (arguments.toOperation == "Delete"):
            print(delete_serial_in_hex(arguments.toFirmware, arguments.toSerialnumber), end='')

# === USAGE EXAMPLE ===
if __name__ == '__main__':
    main()