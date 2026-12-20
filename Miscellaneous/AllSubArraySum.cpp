#include<vector>
using namespace std;
/////////////////////////////////////////////////////////////
// Sum of all Subarrays
// function compute sum all sub - array  O(N)
// arr[i] appears in (i + 1) * (siz - i) sub arrays, so every factor is taken
// modulo MOD before it is multiplied: the product overflows long long long
// before the modulo can bring it back down.
long long SubArraySum(vector<long long>&arr , long long MOD){
    int siz = arr.size();
    long long result = 0;
    // computing sum of subarray using formula
    for (int i = 0; i < siz; i++){
        long long x = ((arr[i] % MOD) + MOD) % MOD;
        x = x * ((i + 1) % MOD) % MOD;
        x = x * ((siz - i) % MOD) % MOD;
        result = (result + x) % MOD;
    }
    // return all subarray sum
    return result;
}
