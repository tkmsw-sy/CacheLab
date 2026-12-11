/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    /* TODO: Find s, E, policy and write_allocate, then report them here. */
  /* 2. 求写分配 write_allocate */
    cache_flush();
    cache_store(0); // 写缺失
    int write_allocate = cache_load(0); // 如果读命中，说明写缺失调入了块，返回 1

    /* 3. 求相联度 E */
    int E = 16;
    // 步长选 2^(b+9)，因为 s 最大为 9，这样保证所有地址永远落在同一个组
    uint32_t step_big = 1u << (b + 9);
    for (int k = 1; k <= 17; k++) {
        cache_flush();
        for (int i = 0; i < k; i++) {
            cache_load(i * step_big);
        }
        
        int all_hit = 1;
        for (int i = 0; i < k; i++) {
            if (cache_load(i * step_big) == 0) {
                all_hit = 0;
                break;
            }
        }
        if (!all_hit) {
            E = k - 1; // 发生替换了，容量就是 k-1
            break;
        }
    }

    /* 4. 求组索引位数 s */
    int s = 9;
    uint32_t step_small = 1u << b;
    for (int s_test = 1; s_test <= 9; s_test++) {
        int N = E * (1 << s_test);
        cache_flush();
        for (int i = 0; i < N; i++) {
            cache_load(i * step_small);
        }
        
        int all_hit = 1;
        for (int i = 0; i < N; i++) {
            if (cache_load(i * step_small) == 0) {
                all_hit = 0;
                break;
            }
        }
        if (!all_hit) {
            s = s_test - 1; // 发生替换，真实的 s 是上一轮
            break;
        }
    }

    /* 5. 求替换策略 policy */
    int policy = POLICY_LRU;
    if (E > 1) {
        int miss_count = 0;
        int total_tests = 100;
        uint32_t step_group = 1u << (b + s); // 保证全落在同一组
        
        for (int t = 0; t < total_tests; t++) {
            cache_flush();
            for (int i = 0; i < E; i++) {
                cache_load(i * step_group); // 填满
            }
            cache_load(0); // 命中 0
            cache_load(E * step_group); // 触发替换
            
            // 如果 0 被换出，就会 miss
            if (cache_load(0) == 0) {
                miss_count++;
            }
        }
        
        // 精确判定：LRU 绝不换出 0，FIFO 必换出 0，介于中间的只能是 RANDOM
        if (miss_count == 0) {
            policy = POLICY_LRU;
        } else if (miss_count == total_tests) {
            policy = POLICY_FIFO;
        } else {
            policy = POLICY_RANDOM;
        }
    }
    /* 6. 提交答案 */
    report(b, s, E, policy, write_allocate);
}
