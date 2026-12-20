#include<bits/stdc++.h>
using namespace std ;
//////////////////////////////////////////////////////////////////

//Ternary Search Discrete
//cost(i) is the value of a function that first decreases then increases
//(a valley) at position i. Replace the body with the real function.
long long cost(int i) {
	return (long long)(i - 7) * (i - 7); // example: the minimum is at i = 7
}
//returns {index of the minimum, the minimum value}
pair<int, long long> ternaryDiscrete(int n) {

	int left = 0, right = n - 1; // set your range
	while (right - left > 3) { // We need 4 different positions
		int g = left + (right - left) / 3, h = right - (right - left) / 3;
        // use > if f increase then decrease
		if (cost(g) < cost(h))  right = h;
		else left = g;
	}

	int solIdx = left;
	long long answer = cost(left);
	// iterate on the remaining
	for (int i = left + 1; i <= right; ++i)
		if (answer > cost(i)) answer = cost(i), solIdx = i;
	return make_pair(solIdx, answer);
}
