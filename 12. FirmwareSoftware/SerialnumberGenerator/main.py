def intel_hex_checksum(record):
    # Remove ':' and convert to list of bytes
    bytes_list = [int(record[i:i+2], 16) for i in range(1, len(record)-2, 2)]
    print(bytes_list)
    total = sum(bytes_list)
    checksum = ((~total + 1) & 0xFF)
    # checksum = (-total) & 0xFF
    return checksum

line = ":10C630004D53542043524720383234363333373247"
print("Checksum (computed):", hex(intel_hex_checksum(line)))
