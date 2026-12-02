class Solution {
    vector<int> parent;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);

        // Union all swappable index pairs
        for (auto& p : pairs) {
            int a = find(p[0]), b = find(p[1]);
            if (a != b) parent[a] = b;
        }

        // Count letters available in each connected component
        vector<array<int, 26>> cnt(n, array<int, 26>{});
        for (int i = 0; i < n; i++) cnt[find(i)][s[i] - 'a']++;

        // Fill each index (left to right) with the smallest remaining letter in its component
        vector<int> ptr(n, 0);
        for (int i = 0; i < n; i++) {
            int r = find(i);
            while (cnt[r][ptr[r]] == 0) ptr[r]++;
            s[i] = 'a' + ptr[r];
            cnt[r][ptr[r]]--;
        }
        return s;
    }
};
