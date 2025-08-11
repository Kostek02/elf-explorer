# ELF Explorer Basic Usage Examples

This guide provides practical examples of using ELF Explorer v0.1 for basic ELF file analysis.

## Table of Contents

1. [Installation](#installation)
2. [Basic Commands](#basic-commands)
3. [ELF Header Analysis](#elf-header-analysis)
4. [JSON Output](#json-output)
5. [Error Handling](#error-handling)
6. [Common Use Cases](#common-use-cases)

## Installation

### Prerequisites

```bash
# macOS
brew install cmake ninja googletest

# Ubuntu/Debian
sudo apt install build-essential cmake ninja-build libgtest-dev
```

### Building

```bash
git clone https://github.com/kljr/elf-explorer.git
cd elf-explorer
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j$(nproc)
```

## Basic Commands

### Getting Help

```bash
# Show help
./elf-explore --help

# Show version
./elf-explore --version
```

### Basic File Analysis

```bash
# Analyze an ELF file (shows header by default)
./elf-explore /bin/ls

# Explicitly show header
./elf-explore /bin/ls --header

# Show header with JSON output
./elf-explore /bin/ls --header --json
```

## ELF Header Analysis

### Example Output

```bash
$ ./elf-explore test.elf
ELF Header:
  Class:   ELF64
  Data:    2's complement, little endian
  Version: 1 (current)
  OS/ABI:  UNIX - System V
  Type:    EXEC
  Machine: Advanced Micro Devices X86-64
```

### Understanding the Output

- **Class**: File format (ELF32 or ELF64)
- **Data**: Byte order (little endian or big endian)
- **Version**: ELF format version
- **OS/ABI**: Operating system and ABI
- **Type**: File type (EXEC, DYN, REL, etc.)
- **Machine**: Target architecture

### JSON Output

```bash
$ ./elf-explore test.elf --json
{
  "header": {
    "class": "ELF64",
    "data": "2's complement, little endian",
    "version": "1 (current)",
    "osabi": "UNIX - System V",
    "type": "EXEC",
    "machine": "Advanced Micro Devices X86-64"
  }
}
```

## Error Handling

### Common Error Scenarios

```bash
# File not found
$ ./elf-explore nonexistent.elf
Error: File not found (File not found)

# Not an ELF file
$ ./elf-explore /etc/passwd
Error reading header: Invalid ELF magic number (Invalid ELF magic number)

# No input file specified
$ ./elf-explore
Error: No input file specified (Invalid arguments)
Use --help for usage information
```

### Error Recovery

```bash
# Check if file exists before analysis
if [ -f "test.elf" ]; then
    ./elf-explore test.elf
else
    echo "File test.elf not found"
fi

# Use in scripts with error checking
./elf-explore test.elf || {
    echo "Analysis failed"
    exit 1
}
```

## Common Use Cases

### 1. Quick File Type Check

```bash
# Check if a file is a valid ELF executable
./elf-explore suspicious_file 2>/dev/null && echo "Valid ELF" || echo "Not ELF"
```

### 2. Architecture Detection

```bash
# Determine target architecture
./elf-explore binary | grep "Machine:"
```

### 3. Batch Analysis

```bash
# Analyze multiple files
for file in *.elf; do
    echo "=== $file ==="
    ./elf-explore "$file" 2>/dev/null || echo "Failed to analyze $file"
done
```

### 4. Integration with Other Tools

```bash
# Combine with file command
file binary && ./elf-explore binary

# Use with find
find /usr/bin -name "*.elf" -exec ./elf-explore {} \;
```

### 5. Scripting Examples

#### Bash Script for ELF Analysis

```bash
#!/bin/bash
# elf_analyzer.sh

if [ $# -eq 0 ]; then
    echo "Usage: $0 <elf_file>"
    exit 1
fi

elf_file="$1"

echo "=== ELF Analysis: $elf_file ==="

# Check if file exists
if [ ! -f "$elf_file" ]; then
    echo "Error: File $elf_file not found"
    exit 1
fi

# Analyze ELF header
echo "Header Information:"
./elf-explore "$elf_file" --header || {
    echo "Error: Failed to analyze $elf_file"
    exit 1
}

echo "=== Analysis Complete ==="
```

#### Python Integration

```python
#!/usr/bin/env python3
# elf_analyzer.py

import subprocess
import json
import sys

def analyze_elf(file_path):
    """Analyze an ELF file using elf-explore"""
    try:
        result = subprocess.run(
            ["./elf-explore", file_path, "--header", "--json"],
            capture_output=True,
            text=True,
            check=True
        )
        return json.loads(result.stdout)
    except subprocess.CalledProcessError as e:
        print(f"Error analyzing {file_path}: {e.stderr}")
        return None
    except json.JSONDecodeError:
        print(f"Error parsing JSON output for {file_path}")
        return None

def main():
    if len(sys.argv) != 2:
        print("Usage: python3 elf_analyzer.py <elf_file>")
        sys.exit(1)
    
    file_path = sys.argv[1]
    analysis = analyze_elf(file_path)
    
    if analysis:
        header = analysis["header"]
        print(f"File: {file_path}")
        print(f"Class: {header['class']}")
        print(f"Machine: {header['machine']}")
        print(f"Type: {header['type']}")
    else:
        sys.exit(1)

if __name__ == "__main__":
    main()
```

## Advanced Usage

### Environment Variables

```bash
# Set output format (when implemented in v0.2)
export ELF_EXPLORER_FORMAT=json

# Enable verbose output (when implemented in v0.2)
export ELF_EXPLORER_VERBOSE=1
```

### Configuration Files

```bash
# Create configuration file (when implemented in v0.2)
cat > ~/.elf-explorer.conf << EOF
[output]
format = json
color = true

[analysis]
default_sections = true
EOF
```

## Troubleshooting

### Common Issues

1. **Permission Denied**
   ```bash
   # Make executable
   chmod +x elf-explore
   ```

2. **Library Not Found**
   ```bash
   # Check dependencies
   ldd elf-explore
   ```

3. **Build Issues**
   ```bash
   # Clean build
   rm -rf build
   mkdir build && cd build
   cmake ..
   make
   ```

### Debug Mode

```bash
# Build with debug information
cmake -DCMAKE_BUILD_TYPE=Debug ..
make

# Run with debug output (when implemented)
./elf-explore --debug test.elf
```

## Future Features

The following features are planned for future versions:

### v0.2 (Coming Soon)
- Section header analysis (`--sections`)
- Program header analysis (`--segments`)
- String extraction (`--strings`)
- Enhanced JSON output

### v0.3 (Planned)
- Symbol table analysis (`--symbols`)
- Hex dump functionality (`--dump`)
- Pattern search (`--grep`)

### v0.4 (Planned)
- Binary comparison (`--diff`)
- Advanced analysis features

## Getting Help

- **Documentation**: See `docs/` directory
- **API Reference**: `docs/api/README.md`
- **ELF Primer**: `docs/elf_primer.md`
- **Architecture Guide**: `docs/architecture.md`
- **Issues**: GitHub Issues page
- **Discussions**: GitHub Discussions

## Contributing

See `docs/contributing.md` for development guidelines and contribution information. 