// Tiny check helper shared by the verify suite. No framework on purpose:
// every test is a single .cpp that includes the snippet it checks and runs
// with `bash verify/run.sh`.
#pragma once
#include <bits/stdc++.h>

using ll = long long;

static int failures = 0;

#define CHECK(cond)                                                            \
	do {                                                                   \
		if (!(cond)) {                                                 \
			std::cerr << "  FAIL line " << __LINE__ << ": " #cond "\n"; \
			++failures;                                            \
		}                                                              \
	} while (0)

#define CHECK_EQ(got, want)                                                    \
	do {                                                                   \
		auto g_ = (got);                                               \
		auto w_ = (want);                                              \
		if (!(g_ == w_)) {                                             \
			std::cerr << "  FAIL line " << __LINE__ << ": got " << g_  \
				  << " want " << w_ << "\n";                   \
			++failures;                                            \
		}                                                              \
	} while (0)

static inline int report(const char *name) {
	if (failures) {
		std::cerr << name << ": " << failures << " failure(s)\n";
		return 1;
	}
	std::cout << name << ": ok\n";
	return 0;
}

static inline std::mt19937 rng(20261220u);
static inline int rnd(int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); }
