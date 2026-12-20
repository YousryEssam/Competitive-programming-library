#include<bits/stdc++.h>
using namespace std;
///////////////////////////////////////////////////////////////////

// max sum of consecutive elements 
// mx starts from the first element, so an array of only negative numbers
// returns its largest element instead of 0
long long maxSubArrySum(vector<long long>& v) {
	int n = v.size();
	if (n == 0) return 0;
	long long sum = 0, mx = v[0];
	int j = 0, bl = 0, br = 1;          // best range is [bl, br)
	for (int i = 0; i < n ; i++){
		sum += v[i];
		if (sum > mx || (sum == mx && i + 1 - j > br - bl)){
			mx = sum;
			bl = j;
			br = i + 1;
		}
		if (sum < 0) sum = 0, j = i + 1;
	}
	return mx;
}
