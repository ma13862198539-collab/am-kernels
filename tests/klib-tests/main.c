#include <am.h>
#include <klib.h>
#include <stdint.h>
#include <limits.h>

#define N 32
static uint8_t data[N];

static void reset(void){
    for (int i = 0; i < N; i++){
        data[i] = i + 1;
    }
}

static void test_memset_case(int start, int len){
    reset();
    memset(data + start, 99, len);

    for (int i = 0; i < N; i++){
        uint8_t expected = i + 1;
        if (i >= start && i < start + len)
        {
            expected = 99;
        }

        if(data[i] != expected){
            halt(1);
        }
    }
}

static void test_memset(){
    for (int start = 0; start < N; start++){
        for (int len = 0; len <= N - start; len++){
            test_memset_case(start, len);
        }
    }
}

static void test_memcpy_case(int src_start, int dst_start, int len){
    uint8_t src[N];
    for (int i = 0; i < N; i++){
        src[i] = 64 + i;
    }

    reset();
    uint8_t *dst = data + dst_start;
    if (dst != memcpy(dst, src + src_start, len))
    {
        halt(2);
    }

    for (int i = 0; i < N; i++){
        uint8_t expected = i + 1;

        if(i >= dst_start && i < dst_start + len){
            expected = src[src_start + i - dst_start];
        }

        if(data[i] != expected || src[i] != 64 + i){
            halt(2);
        }
    }
}

static void test_memcpy(void){
    for (int src_start = 0; src_start < N; src_start++){
        for (int dst_start = 0; dst_start < N; dst_start++){
            for (int len = 0; len <= N - src_start && len <= N - dst_start; len++){
                test_memcpy_case(src_start, dst_start, len);
            }
        }
    }
}

static void test_memmove_case(int src_start, int dst_start, int len){
    reset();

    uint8_t *dst = data + dst_start;
    if (dst != memmove(dst, data + src_start, len))
    {
        halt(3);
    }

    for (int i = 0; i < N; i++){
        uint8_t expected = i + 1;

        if(i >= dst_start && i < dst_start + len){
            expected = src_start + i - dst_start + 1;
        }

        if(data[i] != expected){
            halt(3);
        }
    }
}

static void test_memmove(void){
    for (int src_start = 0; src_start < N; src_start++){
        for (int dst_start = 0; dst_start < N; dst_start++){
            for (int len = 0; len <= N - src_start && len <= N - dst_start; len++){
                test_memmove_case(src_start, dst_start, len);
            }
        }
    }
}

static void test_strcpy_case(int start, int len){
    char src[N];
    for (int i = 0; i < len; i++){
        src[i] = 'A' + i % 26;
    }
    src[len] = '\0';

    reset();
    char *dst = (char *)(data + start);
    if(strcpy(dst, src) !=  dst){
        halt(4);
    }

    for (int i = 0; i < N; i++)
    {
        uint8_t expected = i + 1;
        if(i >= start && i < start + len){
            expected = src[i - start];
        }else if(i == start + len){
            expected = '\0';
        }

        if(data[i] != expected){
            halt(4);
        }
    }
}

static void test_strcpy(void){
    for (int start = 0; start < N; start++){
        for (int len = 0; start + len < N; len++){
            test_strcpy_case(start, len);
        }
    }
}

static void test_strncpy_case(int start, int len, int n){
    char src[N];
    for (int i = 0; i < len; i++){
        src[i] = 'A' + i % 26;
    }
    src[len] = '\0';

    reset();
    char *dst = (char *)(data + start);
    if(strncpy(dst, src, n) !=  dst){
        halt(5);
    }

    for (int i = 0; i < N; i++){
        uint8_t expected = i + 1;

        if(i >= start && i < start + n){
            expected = '\0';
            if(i - start < len){
                expected = src[i - start];
            }
        }

        if(data[i] != expected){
            halt(5);
        }
    }
}

static void test_strncpy(void){
    for (int start = 0; start < N; start++){
        for (int len = 0; len < N; len++){
            for (int n = 0; n <= N - start; n++){
                test_strncpy_case(start, len, n);
            }
        }
    }
}

static void test_strcat_case(int start, int dst_len, int src_len) {
    char src[N];
    for (int i = 0; i < src_len; i++) {
        src[i] = 'a' + i % 26;
    }
    src[src_len] = '\0';

    reset();
    char *dst = (char *)(data + start);
    for (int i = 0; i < dst_len; i++) {
        dst[i] = 'A' + i % 26;
    }
    dst[dst_len] = '\0';

    if (strcat(dst, src) != dst) {
        halt(6);
    }

    int append_start = start + dst_len;
    int end = append_start + src_len;

    for (int i = 0; i < N; i++) {
        uint8_t expected = i + 1;

        if (i >= start && i < append_start) {
            expected = 'A' + (i - start) % 26;
        } else if (i >= append_start && i < end) {
            expected = 'a' + (i - append_start) % 26;
        } else if (i == end) {
            expected = '\0';
        }

        if (data[i] != expected) {
            halt(6);
        }
    }
}

static void test_strcat(void) {
    for (int start = 0; start < N; start++) {
        for (int dst_len = 0; start + dst_len < N; dst_len++) {
            for (int src_len = 0; start + dst_len + src_len < N; src_len++) {
                test_strcat_case(start, dst_len, src_len);
            }
        }
    }
}

static void test_memcmp(void) {
    const uint8_t left[]  = {1, 128, 2};
    const uint8_t right[] = {1, 127, 3};
    const uint8_t equal[] = {1, 128, 2};

    if (memcmp(left + 1, right + 1, 0) != 0) {
        halt(7);
    }
    if (memcmp(left, right, 1) != 0) {
        halt(7);
    }
    if (memcmp(left, equal, sizeof(left)) != 0) {
        halt(7);
    }
    if (memcmp(left, right, sizeof(left)) <= 0) {
        halt(7);
    }
    if (memcmp(right, left, sizeof(right)) >= 0) {
        halt(7);
    }
}

static void test_strlen(void) {
    char src[N + 1];

    for (size_t i = 0; i < N; i++) {
        src[i] = 'A';
    }
    src[N] = '\0';

    for (size_t start = 0; start < N; start++) {
        for (size_t len = 0; start + len < N; len++) {
            size_t end = start + len;
            src[end] = '\0';

            if (strlen(src + start) != len) {
                halt(8);
            }

            src[end] = 'A';
        }
    }
}

static void test_strcmp(void) {
    const unsigned char high[] = {128, 0};
    const unsigned char low[] = {127, 0};

    if (strcmp("abz", "aca") >= 0) {
        halt(9);
    }
    if (strcmp("aca", "abz") <= 0) {
        halt(9);
    }
    if (strcmp("ab", "abc") >= 0) {
        halt(9);
    }
    if (strcmp("ab\0x", "ab\0y") != 0) {
        halt(9);
    }
    if (strcmp((const char *)high, (const char *)low) <= 0) {
        halt(9);
    }
}

static void test_strncmp(void) {
    if (strncmp("a", "b", 0) != 0) {
        halt(10);
    }
    if (strncmp("ab", "abc", 2) != 0) {
        halt(10);
    }
    if (strncmp("ab", "abc", 3) >= 0) {
        halt(10);
    }
    if (strncmp("abc", "ab", 3) <= 0) {
        halt(10);
    }
    if (strncmp("abz", "aca", 3) >= 0) {
        halt(10);
    }
    if (strncmp("ab\0x", "ab\0y", 4) != 0) {
        halt(10);
    }
}

static void test_sprintf_d(void) {
    const struct {
        const char *fmt;
        int value;
        const char *expected;
    } cases[] = {
        {"%d",   0,             "0"},
        {"%d",   INT_MAX / 17,  "126322567"},
        {"%d",   INT_MAX,       "2147483647"},
        {"%d",   INT_MIN,       "-2147483648"},
        {"%d",   INT_MIN + 1,   "-2147483647"},
        {"%d",   UINT_MAX / 17, "252645135"},
        {"%d",   -1,           "-1"},
    
        {"%5d",  42,           "   42"},
        {"%5d",  -42,          "  -42"},
        {"%05d", 42,           "00042"},
        {"%05d", -42,          "-0042"},
        {"%2d",  1234,         "1234"},
    };
    

    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        char out[32];
        memset(out, '#', sizeof(out));
        out[sizeof(out) - 1] = '\0';

        sprintf(out, cases[i].fmt, cases[i].value);

        if (strcmp(out, cases[i].expected) != 0) {
            halt(11);
        }
    }
}

static void test_sprintf_x(void) {
    const struct {
        const char *fmt;
        unsigned int value;
        const char *expected;
    } hex_cases[] = {
        {"%x",   0u,       "0"},
        {"%x",   26u,      "1a"},
        {"%x",   UINT_MAX, "ffffffff"},
        {"%4x",  26u,      "  1a"},
        {"%04x", 26u,      "001a"},
    };

    for (size_t i = 0; i < sizeof(hex_cases) / sizeof(hex_cases[0]); i++) {
        char out[32];
        memset(out, '#', sizeof(out));
        out[sizeof(out) - 1] = '\0';

        sprintf(out, hex_cases[i].fmt, hex_cases[i].value);
        if (strcmp(out, hex_cases[i].expected) != 0) {
            halt(12);
        }
    }
}

static void test_sprintf_text(void) {
    char out[32];
    const char expected[] = "[abc][]%Z";

    memset(out, '#', sizeof(out));
    out[sizeof(out) - 1] = '\0';

    int count = sprintf(out, "[%s][%s]%%%c", "abc", "", 'Z');

    if (count != (int)(sizeof(expected) - 1) ||
        strcmp(out, expected) != 0) {
        halt(13);
    }
}

int main(const char *args){
    (void)args;
    test_memset();
    test_memcpy();
    test_memmove();
    test_strcpy();
    test_strncpy();
    test_strcat();

    test_memcmp();
    test_strlen();
    test_strcmp();
    test_strncmp();

    test_sprintf_d();
    test_sprintf_x();
    test_sprintf_text();
    return 0;
}