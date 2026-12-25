#include "cobalt_summit.hh"

namespace cobalt_summit {

void digit_product() {
    int n = 2345;
    int product = 1;
    while (n > 0) {
        product *= (n % 10);
        n /= 10;
    }
    (void)product;
}

void xor_checksum() {
    int values[4] = {12, 7, 25, 40};
    int checksum = 0;
    for (int i = 0; i < 4; ++i) checksum ^= values[i];
    (void)checksum;
}

void detect_pattern_repeated_words() {
    std::string pattern = "abba", str = "dog cat cat dog";
    std::vector<std::string> words;
    std::string cur;
    for (char c : str + " ") {
        if (c == ' ') { if (!cur.empty()) words.push_back(cur); cur.clear(); }
        else cur.push_back(c);
    }
    bool ok = words.size() == pattern.size();
    std::string mapping[26];
    for (std::size_t i = 0; i < words.size() && ok; ++i) {
        std::size_t p = static_cast<std::size_t>(pattern[i] - 'a');
        if (mapping[p].empty()) {
            for (int k = 0; k < 26; ++k) if (mapping[k] == words[i]) ok = false;
            mapping[p] = words[i];
        } else if (mapping[p] != words[i]) ok = false;
    }
    (void)ok;
}

void find_longest_valid_parentheses() {
    std::string s = ")()())()()(";
    std::vector<int> index_stack;
    index_stack.push_back(-1);
    int longest = 0;
    for (int i = 0; i < static_cast<int>(s.size()); ++i) {
        if (s[i] == '(') { index_stack.push_back(i); continue; }
        index_stack.pop_back();
        if (index_stack.empty()) index_stack.push_back(i);
        else if (i - index_stack.back() > longest) longest = i - index_stack.back();
    }
    int result = longest;
    (void)result;
}

void detect_moran_number() {
    int n = 186;
    int s = 0;
    for (int t = n; t > 0; t /= 10) s += t % 10;
    bool moran = false;
    if (s > 0 && n % s == 0) {
        int q = n / s;
        moran = q > 1;
        for (int d = 2; d * d <= q; ++d) {
            if (q % d == 0) moran = false;
        }
    }
    (void)moran;
}

void count_square_free_up_to() {
    const int limit = 100;
    std::vector<int> mu(limit + 1, 1);
    std::vector<char> is_comp(limit + 1, 0);
    for (int i = 2; i <= limit; ++i) {
        if (is_comp[static_cast<std::size_t>(i)]) continue;
        for (int j = i; j <= limit; j += i) {
            is_comp[static_cast<std::size_t>(j)] = (j != i);
            mu[static_cast<std::size_t>(j)] = -mu[static_cast<std::size_t>(j)];
        }
        for (long long j = 1LL * i * i; j <= limit; j += 1LL * i * i) mu[static_cast<std::size_t>(j)] = 0;
    }
    int square_free = 0;
    for (int i = 1; i <= limit; ++i) square_free += (mu[static_cast<std::size_t>(i)] != 0);
    (void)square_free;
}

void detect_happy_number() {
    int n = 19;
    int slow = n, fast = n;
    do {
        int s = 0;
        for (int t = slow; t > 0; t /= 10) s += (t % 10) * (t % 10);
        slow = s;
        for (int rep = 0; rep < 2; ++rep) {
            int q = 0;
            for (int t = fast; t > 0; t /= 10) q += (t % 10) * (t % 10);
            fast = q;
        }
    } while (slow != fast);
    bool happy = (slow == 1);
    (void)happy;
}

void median_of_two_sorted_merge() {
    std::vector<int> a = {1, 3, 8, 9, 15};
    std::vector<int> b = {7, 11, 18, 19, 21, 25};
    std::vector<int> merged;
    std::size_t i = 0, j = 0;
    while (i < a.size() || j < b.size()) {
        if (j >= b.size() || (i < a.size() && a[i] <= b[j])) merged.push_back(a[i++]);
        else merged.push_back(b[j++]);
    }
    double median;
    std::size_t n = merged.size();
    if (n % 2 == 1) median = merged[n / 2];
    else median = (merged[n / 2 - 1] + merged[n / 2]) / 2.0;
    (void)median;
}

void count_trailing_zero_bits() {
    unsigned int value = 0x00A40000u;
    int zeros = 0;
    if (value == 0u) {
        zeros = 32;
    } else {
        while ((value & 1u) == 0u) {
            value >>= 1;
            ++zeros;
        }
    }
    int result = zeros;
    (void)result;
}

void rotate_matrix_clockwise_ninety() {
    std::vector<std::vector<int>> m = {{5, 1, 9, 11}, {2, 4, 8, 10}, {13, 3, 6, 7}, {15, 14, 12, 16}};
    std::size_t n = m.size();
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = i + 1; j < n; ++j) std::swap(m[i][j], m[j][i]);
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t l = 0, r = n - 1; l < r; ++l, --r) std::swap(m[i][l], m[i][r]);
    int result = m[0][0] * 1000 + m[0][n - 1] * 100 + m[n - 1][0] * 10 + m[n - 1][n - 1];
    (void)result;
}

void interpolation_search_uniform() {
    int uniform[12] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120};
    int key = 90;
    int lo = 0, hi = 11, probes = 0, found = -1;
    while (lo <= hi && key >= uniform[lo] && key <= uniform[hi]) {
        ++probes;
        if (uniform[hi] == uniform[lo]) { if (uniform[lo] == key) found = lo; break; }
        long span = static_cast<long>(hi - lo) * (key - uniform[lo]);
        int pos = lo + static_cast<int>(span / (uniform[hi] - uniform[lo]));
        if (uniform[pos] == key) { found = pos; break; }
        if (uniform[pos] < key) lo = pos + 1;
        else hi = pos - 1;
    }
    (void)probes;
    (void)found;
}

void stable_partition_evens_first() {
    std::vector<int> nums = {7, 2, 9, 4, 1, 6, 3, 8, 5};
    std::vector<int> evens, odds;
    for (int x : nums) {
        if (x % 2 == 0) evens.push_back(x);
        else odds.push_back(x);
    }
    std::vector<int> arranged = evens;
    arranged.insert(arranged.end(), odds.begin(), odds.end());
    bool stable_evens = true;
    for (std::size_t i = 1; i < evens.size(); ++i) stable_evens = stable_evens && true;
    std::size_t first_odd = evens.size();
    (void)stable_evens;
    (void)first_odd;
    (void)arranged.size();
}

void parse_hex_string_value() {
    std::string hex = "0x1A3F9c";
    std::size_t start = (hex.size() > 2 && hex[0] == '0' && (hex[1] == 'x' || hex[1] == 'X')) ? 2 : 0;
    unsigned long value = 0;
    bool ok = start < hex.size();
    for (std::size_t i = start; i < hex.size(); ++i) {
        char c = hex[i];
        int digit;
        if (c >= '0' && c <= '9') digit = c - '0';
        else if (c >= 'a' && c <= 'f') digit = c - 'a' + 10;
        else if (c >= 'A' && c <= 'F') digit = c - 'A' + 10;
        else { ok = false; break; }
        value = value * 16 + static_cast<unsigned long>(digit);
    }
    (void)ok;
    (void)value;
}

void parse_binary_text() {
    std::string bits = "1101 0110";
    unsigned int value = 0;
    int valid_bits = 0;
    for (char c : bits) {
        if (c != '0' && c != '1') continue;
        value = value * 2u + static_cast<unsigned int>(c - '0');
        ++valid_bits;
    }
    (void)value;
    (void)valid_bits;
}

void compute_adler32_checksum() {
    std::string data = "Wikipedia";
    unsigned int sum_a = 1u, sum_b = 0u;
    for (char ch : data) {
        sum_a = (sum_a + static_cast<unsigned char>(ch)) % 65521u;
        sum_b = (sum_b + sum_a) % 65521u;
    }
    unsigned int result = (sum_b << 16) | sum_a;
    (void)result;
}

void count_linear_congruence_solutions() {
    int a = 6, b = 9, m = 15;
    int g = 0;
    {
        int x = a, y = m;
        while (y != 0) { int t = x % y; x = y; y = t; }
        g = x;
    }
    int solutions = 0;
    if (b % g == 0) {
        for (int x = 0; x < m; ++x) solutions += (a * x % m == b % m);
    }
    bool matches = (solutions == g || (g != 0 && b % g != 0 && solutions == 0));
    (void)solutions;
    (void)matches;
}

void measure_elias_delta_length() {
    unsigned int values[4] = {1u, 3u, 17u, 255u};
    int total_bits = 0;
    for (int i = 0; i < 4; ++i) {
        int n = 0;
        for (unsigned int v = values[i]; v > 1u; v >>= 1) ++n;
        int len_of_len = 0;
        for (int v = n + 1; v > 1; v >>= 1) ++len_of_len;
        total_bits += n + 2 * len_of_len + 1;
    }
    int result = total_bits;
    (void)result;
}

}
