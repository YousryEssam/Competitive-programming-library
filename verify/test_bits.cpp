#include "check.h"
#include "../Bits/Bits.cpp"

int main() {
	// is_Power_Of_Two: 0 is not a power of two
	CHECK(!is_Power_Of_Two(0));
	for (int k = 0; k <= 40; k++) CHECK(is_Power_Of_Two(1LL << k));
	for (long long x = 1; x < 5000; x++) {
		bool want = (x & (x - 1)) == 0 && x > 0;
		CHECK_EQ(is_Power_Of_Two(x), want);
	}

	for (int bit = 0; bit < 31; bit++) {
		long long n = (1LL << bit);
		CHECK(get_bit(n, bit));
		change_bit_to_0(n, bit);
		CHECK_EQ(n, 0LL);
		change_bit_to_1(n, bit);
		CHECK_EQ(n, 1LL << bit);
		flip_bit(n, bit);
		CHECK_EQ(n, 0LL);
		flip_bit(n, bit);
		CHECK_EQ(n, 1LL << bit);
		CHECK_EQ(first_bit_equal_to_1(n), bit);
		CHECK_EQ(countBits(n), bit + 1);
		CHECK_EQ(numberOfOnes((int)n), 1);
	}

	for (long long x = 1; x < 2000; x++) {
		CHECK_EQ(countBits(x), 64 - __builtin_clzll(x));
		CHECK_EQ(numberOfOnes((int)x), __builtin_popcount((int)x));
		long long y = x;
		change_first_equal_to_1(y);   // clear the lowest set bit
		CHECK_EQ(y, x & (x - 1));
		y = x;
		change_first_equal_to_0(y);   // set the lowest clear bit
		CHECK_EQ(y, x | (x + 1));
	}

	// number of zeros at bit i among 0 .. n-1
	for (int i = 0; i < 8; i++)
		for (int n = 0; n <= 300; n++) {
			int want = 0;
			for (int x = 0; x < n; x++) if (!((x >> i) & 1)) want++;
			CHECK_EQ(numOfZeros(n, i), want);
		}

	// 12 = 1100 -> 1111 = 15; 11 = 1011 -> 1000 = 8
	CHECK_EQ(turn_On_Last_Consecutive_Zeroes(12), 15);
	CHECK_EQ(turn_Off_Last_Consecutive_Ones(11), 8);
	CHECK_EQ(turn_Off_Last_Consecutive_Ones(15), 0);
	return report("bits");
}
