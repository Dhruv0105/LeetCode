
class Solution {
public:
    vector<int> leftmostBuildingQueries(vector<int>& heights,
                                        vector<vector<int>>& queries) {
        int n = heights.size();
        int q = queries.size();
        vector<int> ans(q, -1);
        vector<vector<pair<int, int>>> pending(n);
        for (int i = 0; i < q; i++) {
            int a = queries[i][0];
            int b = queries[i][1];
            if (a > b) swap(a, b);
            if (a == b) {
                ans[i] = a;
            }
            else if (heights[a] < heights[b]) {
                ans[i] = b;
            }
            else {
                pending[b].push_back({
                    max(heights[a], heights[b]), i
                });
            }
        }
        vector<int> st;
        for (int i = n - 1; i >= 0; i--) {
            for (auto& [h, idx] : pending[i]) {
                int left = 0;
                int right = (int)st.size() - 1;
                int pos = -1;
                while (left<=right) {
                    int mid = left + (right-left)/2;
                    if (heights[st[mid]] > h) {
                        pos = mid;
                        left = mid+1;
                    }
                    else {
                        right = mid-1;
                    }
                }
                if (pos != -1) {
                    ans[idx] = st[pos];
                }
            }
            while (!st.empty() &&
                   heights[st.back()] <= heights[i]) {
                st.pop_back();
            }
            st.push_back(i);
        }
        return ans;
    }
};
