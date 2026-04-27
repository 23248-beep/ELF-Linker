#!/bin/bash

# Create output directory for tests if it doesn't exist
mkdir -p tests
cd tests

# Create math.c
cat << 'EOF' > math.c
int math_global_var = 42;

int add(int a, int b) {
    return a + b;
}
EOF

# Create main.c
cat << 'EOF' > main.c
extern int math_global_var;
int add(int a, int b);

int main() {
    int result = add(10, math_global_var);
    return result;
}
EOF

# Compile to object files
gcc -c math.c -o math.o
gcc -c main.c -o main.o

echo "Generated math.o and main.o successfully."
