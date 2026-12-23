#include "solve.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "city.h"

static double calc_distance(const City *city, int n, const int *route) {
    double sum_d = 0.0;
    for (int i = 0; i < n; i++) {
        const int c0 = route[i];
        const int c1 = route[(i + 1) % n];
        sum_d += distance(get_city(city, c0), get_city(city, c1));
    }
    return sum_d;
}

static void reverse_route(int *route, int left, int right) {
    while (left < right) {
        int tmp = route[left];
        route[left] = route[right];
        route[right] = tmp;
        left++;
        right--;
    }
}

static void make_random_route(int *route, int n) {
    for (int i = 0; i < n; i++) {
        route[i] = i;
    }
    for (int i = n - 1; i > 1; i--) {
        int j = 1 + rand() % i;
        int tmp = route[i];
        route[i] = route[j];
        route[j] = tmp;
    }
}

static double hill_climb_2opt(const City *city, int n, int *route) {
    double best_d = calc_distance(city, n, route);
    int improved = 1;

    while (improved) {
        improved = 0;
        int best_i = -1;
        int best_j = -1;
        double min_d = best_d;

        for (int i = 1; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                reverse_route(route, i, j);
                double d = calc_distance(city, n, route);
                if (d < min_d - 1e-9) {
                    min_d = d;
                    best_i = i;
                    best_j = j;
                    improved = 1;
                }
                reverse_route(route, i, j);
            }
        }

        if (improved) {
            reverse_route(route, best_i, best_j);
            best_d = min_d;
        }
    }

    return best_d;
}

double solve(const City *city, int n, int *route, int *visited) {
    (void)visited;
    srand(0);

    const int num_trials = 100;
    int *cur_route = (int *)malloc(sizeof(int) * n);
    int *best_route = (int *)malloc(sizeof(int) * n);
    if (cur_route == NULL || best_route == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }

    double best_d = -1.0;

    for (int t = 0; t < num_trials; t++) {
        make_random_route(cur_route, n);
        double d = hill_climb_2opt(city, n, cur_route);
        if (best_d < 0.0 || d < best_d) {
            best_d = d;
            memcpy(best_route, cur_route, sizeof(int) * n);
        }
    }

    memcpy(route, best_route, sizeof(int) * n);
    free(cur_route);
    free(best_route);
    return best_d;
}
