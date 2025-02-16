# List of Unicode values for Material Symbols
unicode_values = ['f02e', 'e87c', 'E87E']

# Convert Unicode values to characters
symbols = [chr(int(value, 16)) for value in unicode_values]

# Print the characters for copying 
for symbol in symbols:
    print(symbol)
