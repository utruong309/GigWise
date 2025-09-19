#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TYPE_SIZE 4

static void int_to_4bit_array(int value, int bits[TYPE_SIZE]) {
	unsigned int masked = (unsigned int)(value) & 0xF; // keep lower 4 bits
	for (int i = 0; i < TYPE_SIZE; i++) {
		bits[i] = (masked >> i) & 1;
	}
}

static void print_bits_msb_first(const int bits[TYPE_SIZE]) {
	for (int i = TYPE_SIZE - 1; i >= 0; i--) {
		printf("%d", bits[i]);
	}
}

static int bits_to_unsigned(const int bits[TYPE_SIZE]) {
	int value = 0;
	for (int i = 0; i < TYPE_SIZE; i++) {
		value |= (bits[i] & 1) << i;
	}
	return value;
}

static int bits_to_signed(const int bits[TYPE_SIZE]) {
	int unsigned_value = bits_to_unsigned(bits);
	int msb = bits[TYPE_SIZE - 1];
	if (msb) {
		return unsigned_value - (1 << TYPE_SIZE);
	} else {
		return unsigned_value;
	}
}

int add(int a[TYPE_SIZE], int b[TYPE_SIZE], int c[TYPE_SIZE], int carryin) {
	int carry = carryin & 1;
	for (int i = 0; i < TYPE_SIZE; i++) {
		int ai = a[i] & 1;
		int bi = b[i] & 1;
		int sum = ai ^ bi ^ carry;
		c[i] = sum & 1;
		carry = (ai & bi) | (ai & carry) | (bi & carry);
	}
	return carry & 1; // carry out of MSB
}

int main(int argc, char *argv[]) {
	if (argc != 4) {
		printf("usage: ./compute <num1> <op> <num2>\n");
		return 1;
	}

	char *endptr1 = NULL;
	char *endptr2 = NULL;
	long a_input = strtol(argv[1], &endptr1, 10);
	long b_input = strtol(argv[3], &endptr2, 10);
	if ((endptr1 == argv[1]) || (endptr2 == argv[3])) {
		printf("usage: ./compute <num1> <op> <num2>\n");
		return 1;
	}

	char op = 0;
	if (strlen(argv[2]) == 1) {
		op = argv[2][0];
	}
	if (op != '+' && op != '-') {
		printf("Invalid operator\n");
		return 1;
	}

	int a_bits[TYPE_SIZE];
	int b_bits[TYPE_SIZE];
	int result_bits[TYPE_SIZE];

	int_to_4bit_array((int)a_input, a_bits);
	int_to_4bit_array((int)b_input, b_bits);

	// Print inputs in requested form
	printf("a: %ld = ", a_input);
	print_bits_msb_first(a_bits);
	printf("\n");
	printf("b: %ld = ", b_input);
	print_bits_msb_first(b_bits);
	printf("\n");

	int carryout = 0;
	if (op == '+') {
		carryout = add(a_bits, b_bits, result_bits, 0);
	} else { // op == '-'
		int b_inverted[TYPE_SIZE];
		for (int i = 0; i < TYPE_SIZE; i++) {
			b_inverted[i] = b_bits[i] ^ 1; // ones' complement
		}
		carryout = add(a_bits, b_inverted, result_bits, 1); // a + (~b) + 1
	}

	printf("result: ");
	print_bits_msb_first(result_bits);
	printf("\n");

	int unsigned_value = bits_to_unsigned(result_bits);
	int signed_value = bits_to_signed(result_bits);

	printf("Value as an unsigned integer (carryout = %d): %d\n", carryout, unsigned_value);
	printf("Value as a signed integer (carryout = %d): %d\n", carryout, signed_value);

	return 0;
}

