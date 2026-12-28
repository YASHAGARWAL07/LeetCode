
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();

        vector<int> diff(n + 1, 0);

        // Mark the coverage of existing working bulbs
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        // Build the illuminated array
        vector<bool> covered(n, false);

        int active = 0;

        for (int i = 0; i < n; i++) {
            active += diff[i];
            covered[i] = (active > 0);
        }

        // Greedily cover unilluminated positions
        int ans = 0;

        for (int i = 0; i < n; i++) {
            if (!covered[i]) {
                ans++;

                // Place an additional bulb at i + 1
                // It illuminates i, i + 1 and i + 2
                for (int j = i; j < min(n, i + 3); j++) {
                    covered[j] = true;
                }
            }
        }

        return ans;
    }
};
