class Solution {
public:
    int solve(int pos, vector<int>& a) {
        if (pos == 1) return 1; 

        int count = 0;
        for (int i = 0; i < pos; i++) {
            if (a[i] % pos == 0 || pos % a[i] == 0) {
                swap(a[i], a[pos - 1]);
                count += solve(pos - 1, a);
                swap(a[i], a[pos - 1]);
            }
        }
        return count;
    }

    int countArrangement(int n) {
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = i + 1;
        return solve(n, a);
    }
};

// Time Complexity (TC): O(k)
// Space Complexity (SC): O(n)

// Sabse pehle 1 se n tak ke numbers ka ek vector 'a' banayge then usme value assign arege such that a[i] = i+1, or base condition, and given condition apply karege then if condition true hoti hai to count++ karege
