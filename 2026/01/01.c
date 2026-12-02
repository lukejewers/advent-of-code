#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM 1000

typedef struct {
    int num, count;
} Pair;

int part_1(const int counts[MAX_NUM])
{
    Pair first = {0}, second = {0}, third = {0};
    for (int n = 0; n < MAX_NUM; n++) {
        Pair curr = { .num = n, .count = counts[n] };
        if (curr.count > first.count) {
            third = second;
            second = first;
            first = curr;
        } else if (curr.count > second.count) {
            third = second;
            second = curr;
        } else if (curr.count > third.count) {
            third = curr;
        }
    }
    return first.num * second.num * third.num;
}

int part_2(const int counts[MAX_NUM])
{
    Pair first = { .count = INT_MAX }, second = first, third = first;
    for (int n = 0; n < MAX_NUM; n++) {
        if (counts[n] == 0) continue;
        Pair curr = { .num = n, .count = counts[n] };
        if (curr.count < first.count) {
            third = second;
            second = first;
            first = curr;
        } else if (curr.count < second.count) {
            third = second;
            second = curr;
        } else if (curr.count < third.count) {
            third = curr;
        }
    }
    return first.num * second.num * third.num;
}

void parse_file(const char *filepath, int *counts)
{
    FILE *f = fopen(filepath, "r");
    assert(f);

    int num;
    while (fscanf(f, "%d", &num) == 1) {
        assert(num >= 0 && num < MAX_NUM);
        counts[num]++;
    }

    fclose(f);
}

int main(int argc, char **argv)
{
    assert(argc == 2);
    const char *filepath = argv[1];

    int counts[MAX_NUM] = {0};
    parse_file(filepath, counts);

    if (strcmp(filepath, "01.sample.input") == 0) assert(part_1(counts) == 186276);
    else if (strcmp(filepath, "01.input") == 0) assert(part_1(counts) == 294403265);

    if (strcmp(filepath, "01.sample.input") == 0) assert(part_2(counts) == 193050);
    else if (strcmp(filepath, "01.input") == 0) assert(part_2(counts) == 27766011);

    return 0;
}
