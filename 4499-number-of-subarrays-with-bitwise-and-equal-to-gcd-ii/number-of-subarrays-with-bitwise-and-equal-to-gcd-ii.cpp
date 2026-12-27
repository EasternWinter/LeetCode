class Solution {
struct Block {
        int val;
        int l;
        int r;
    };

    // Dual Fenwick Tree supporting 1-indexed range add and range sum in O(log n)
    struct RangeBIT {
        int n;
        vector<long long> b1, b2;

        RangeBIT(int n) : n(n), b1(n + 2, 0), b2(n + 2, 0) {}

        void add(vector<long long>& bit, int idx, long long val) {
            for (; idx <= n; idx += idx & -idx) {
                bit[idx] += val;
            }
        }

        long long query(const vector<long long>& bit, int idx) const {
            long long res = 0;
            for (; idx > 0; idx -= idx & -idx) {
                res += bit[idx];
            }
            return res;
        }

        // Add val to every index in [l, r] (1-indexed)
        void range_add(int l, int r, long long val) {
            add(b1, l, val);
            add(b1, r + 1, -val);
            add(b2, l, val * (l - 1));
            add(b2, r + 1, -val * r);
        }

        long long prefix_sum(int idx) const {
            return query(b1, idx) * idx - query(b2, idx);
        }

        // Sum of values in [l, r] (1-indexed)
        long long range_sum(int l, int r) const {
            return prefix_sum(r) - prefix_sum(l - 1);
        }
    };

public:
    vector<long long> countSubarrays(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        int q = queries.size();

        // Group queries by right endpoint r
        vector<vector<pair<int, int>>> queries_at_r(n);
        for (int i = 0; i < q; ++i) {
            queries_at_r[queries[i][1]].push_back({queries[i][0], i});
        }

        RangeBIT bit(n);
        vector<long long> ans(q, 0);
        vector<Block> and_blocks, gcd_blocks;

        for (int r = 0; r < n; ++r) {
            int x = nums[r];

            // Update bitwise AND blocks for subarrays ending at r
            vector<Block> next_and;
            next_and.reserve(and_blocks.size() + 1);
            for (const auto& b : and_blocks) {
                int nval = b.val & x;
                if (!next_and.empty() && next_and.back().val == nval) {
                    next_and.back().r = b.r;
                } else {
                    next_and.push_back({nval, b.l, b.r});
                }
            }
            if (!next_and.empty() && next_and.back().val == x) {
                next_and.back().r = r;
            } else {
                next_and.push_back({x, r, r});
            }
            and_blocks.swap(next_and);

            // Update GCD blocks for subarrays ending at r
            vector<Block> next_gcd;
            next_gcd.reserve(gcd_blocks.size() + 1);
            for (const auto& b : gcd_blocks) {
                int nval = std::gcd(b.val, x);
                if (!next_gcd.empty() && next_gcd.back().val == nval) {
                    next_gcd.back().r = b.r;
                } else {
                    next_gcd.push_back({nval, b.l, b.r});
                }
            }
            if (!next_gcd.empty() && next_gcd.back().val == x) {
                next_gcd.back().r = r;
            } else {
                next_gcd.push_back({x, r, r});
            }
            gcd_blocks.swap(next_gcd);

            // Intersect matching AND and GCD intervals and add +1 to their starting indices
            size_t p = 0, s = 0;
            while (p < and_blocks.size() && s < gcd_blocks.size()) {
                int left = max(and_blocks[p].l, gcd_blocks[s].l);
                int right = min(and_blocks[p].r, gcd_blocks[s].r);

                if (left <= right && and_blocks[p].val == gcd_blocks[s].val) {
                    bit.range_add(left + 1, right + 1, 1);
                }

                if (and_blocks[p].r < gcd_blocks[s].r) {
                    ++p;
                } else if (gcd_blocks[s].r < and_blocks[p].r) {
                    ++s;
                } else {
                    ++p;
                    ++s;
                }
            }

            // Answer all queries ending at r
            for (const auto& [ql, qidx] : queries_at_r[r]) {
                ans[qidx] = bit.range_sum(ql + 1, r + 1);
            }
        }

        return ans;
    }
};