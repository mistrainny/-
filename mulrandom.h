#pragma once
#include<random>
#include<cstdlib>
#include<ctime>
#include <optional>
#include<vector>
#include <stdexcept>
#include <utility> 
namespace mul {
    template<typename T>
    T random(T start, T end, int times, std::optional<uint64_t> seed = std::nullopt) {

        // 1. 检查次数
        if (times <= 0) {
            throw std::invalid_argument("mulrandom: 'times' must be > 0");
        }

        // 2. 检查范围（如果你不想自动交换，就抛异常）
        if (start > end) {
            throw std::invalid_argument("mulrandom: 'start' must be <= 'end'");
        }
        static thread_local std::mt19937_64 gen;
        if (seed) {
            std::seed_seq seq{
                static_cast<uint32_t>(*seed),          // 种子低 32 位
                static_cast<uint32_t>(*seed >> 32),    // 种子高 32 位
                static_cast<uint32_t>(start),             // 下界也参与播种
                static_cast<uint32_t>(end),             // 上界也参与播种
                static_cast<uint32_t>(times)           // 次数也参与播种
            };
            gen.seed(seq);
        }
        else {
            // 随机模式：只在第一次调用时用 random_device 播种
        // 之后复用同一个引擎，序列继续往下走
            static thread_local bool inited = false;
            if (!inited) {
                gen.seed(std::random_device{}());  // 从系统熵源取种子
                inited = true;
            }
        }
        std::vector<T> samples(times);
        if constexpr (std::is_integral_v<T>)
        {
            std::uniform_int_distribution<T> dist(start, end);
            for (auto& x : samples) {
                x = dist(gen);
            }
        }
        else
        {
            std::uniform_real_distribution<T> dist(start, end);
            for (auto& x : samples) {
                x = dist(gen);
            }
        }
       
        // 第二阶段：在 times 个候选里随机挑一个作为最终结果
        // pick 生成 [0, times-1] 的下标
        std::uniform_int_distribution<int> pick(0, times - 1);
        return samples[pick(gen)];                 // 返回被选中的候选
    }
}

