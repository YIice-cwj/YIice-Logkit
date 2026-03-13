#include <chrono>
#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include "yiicelogkit.h"

void test_sync_logging(yiicelogkit::core::base_logger& logger, int log_count) {
    std::cout << "测试同步日志模式..." << std::endl;
    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < log_count; ++i) {
        logger.info("这是一条同步日志消息 #" + std::to_string(i));
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "同步模式: " << log_count
              << " 条日志耗时: " << duration.count() << " 毫秒" << std::endl;
    std::cout << "平均每条日志耗时: " << duration.count() / (double)log_count
              << " 毫秒" << std::endl;
}

void test_async_logging(yiicelogkit::core::base_logger& logger, int log_count) {
    std::cout << "\n启用异步日志模式..." << std::endl;
    logger.set_async(true);

    std::cout << "测试异步日志模式..." << std::endl;
    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < log_count; ++i) {
        logger.info("这是一条异步日志消息 #" + std::to_string(i));
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "异步模式: " << log_count
              << " 条日志耗时: " << duration.count() << " 毫秒" << std::endl;
    std::cout << "平均每条日志耗时: " << duration.count() / (double)log_count
              << " 毫秒" << std::endl;

    std::cout << "\n等待异步日志处理完成..." << std::endl;
    // 等待一段时间让异步线程处理完所有日志
    std::this_thread::sleep_for(std::chrono::seconds(2));
    logger.flush();
}

void test_multithread_logging(yiicelogkit::core::base_logger& logger,
                              bool async,
                              int thread_count,
                              int logs_per_thread) {
    std::string mode = async ? "异步" : "同步";
    if (!async) {
        logger.set_async(false);
    } else {
        logger.set_async(true);
    }

    std::cout << "\n测试多线程" << mode << "日志模式 (" << thread_count
              << " 线程)" << std::endl;

    std::vector<std::thread> threads;
    auto start = std::chrono::high_resolution_clock::now();

    for (int t = 0; t < thread_count; ++t) {
        threads.emplace_back([&logger, t, logs_per_thread, &mode]() {
            for (int i = 0; i < logs_per_thread; ++i) {
                logger.info("线程 " + std::to_string(t) + " 的" + mode +
                            "日志消息 #" + std::to_string(i));
            }
        });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    int total_logs = thread_count * logs_per_thread;

    std::cout << mode << "多线程模式: " << total_logs
              << " 条日志耗时: " << duration.count() << " 毫秒" << std::endl;
    std::cout << "平均每条日志耗时: " << duration.count() / (double)total_logs
              << " 毫秒" << std::endl;

    if (async) {
        std::cout << "等待异步日志处理完成..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(2));
        logger.flush();
    }
}

// 高耗时场景：大量日志测试
void test_large_volume_logging(yiicelogkit::core::base_logger& logger,
                               bool async) {
    std::string mode = async ? "异步" : "同步";
    if (!async) {
        logger.set_async(false);
    } else {
        logger.set_async(true);
    }

    std::cout << "\n=== 高耗时场景：" << mode
              << "大量日志测试 ===" << std::endl;
    const int log_count = 10000;  // 大量日志

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < log_count; ++i) {
        logger.info("高容量" + mode + "日志消息 #" + std::to_string(i) +
                    " - 测试系统在大量日志情况下的性能表现");
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << mode << "大量日志模式: " << log_count
              << " 条日志耗时: " << duration.count() << " 毫秒" << std::endl;
    std::cout << "平均每秒处理日志数: "
              << (log_count * 1000.0) / duration.count() << " 条/秒"
              << std::endl;

    if (async) {
        std::cout << "等待异步日志处理完成..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(5));
        logger.flush();
    }
}

// 高耗时场景：大消息体积测试
void test_large_message_logging(yiicelogkit::core::base_logger& logger,
                                bool async) {
    std::string mode = async ? "异步" : "同步";
    if (!async) {
        logger.set_async(false);
    } else {
        logger.set_async(true);
    }

    std::cout << "\n=== 高耗时场景：" << mode
              << "大消息体积测试 ===" << std::endl;

    // 创建一个大消息（约10KB）
    std::string large_message;
    large_message.reserve(10240);
    for (int i = 0; i < 10240; ++i) {
        large_message += "X";
    }

    const int log_count = 1000;  // 发送1000条大消息

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < log_count; ++i) {
        // 优化：预先计算字符串以减少重复拼接
        std::string msg = "大消息测试 #" + std::to_string(i) + " - ";
        msg += large_message; // 直接追加大的消息内容
        logger.info(std::move(msg)); // 使用移动语义
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    double total_size_mb =
        (large_message.size() * log_count) / (1024.0 * 1024.0);
    std::cout << mode << "大消息模式: " << log_count << " 条大消息(约"
              << total_size_mb << "MB)耗时: " << duration.count() << " 毫秒"
              << std::endl;
    std::cout << "吞吐量: " << (total_size_mb * 1000.0) / duration.count()
              << " MB/秒" << std::endl;

    if (async) {
        std::cout << "等待异步日志处理完成..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(5));
        logger.flush();
    }
}

// 高耗时场景：持续压力测试
void test_sustained_pressure(yiicelogkit::core::base_logger& logger,
                             bool async) {
    std::string mode = async ? "异步" : "同步";
    if (!async) {
        logger.set_async(false);
    } else {
        logger.set_async(true);
    }

    std::cout << "\n=== 高耗时场景：" << mode
              << "持续压力测试 ===" << std::endl;

    const int duration_seconds = 10;  // 持续10秒
    const int batch_size = 100;       // 每批日志数量

    auto start = std::chrono::high_resolution_clock::now();
    auto end_time = start + std::chrono::seconds(duration_seconds);
    int total_logs = 0;

    while (std::chrono::high_resolution_clock::now() < end_time) {
        for (int i = 0; i < batch_size; ++i) {
            logger.info("持续压力测试消息 #" + std::to_string(total_logs + i));
        }
        total_logs += batch_size;

        // 短暂休眠避免CPU占用过高
        if (async) {
            std::this_thread::sleep_for(std::chrono::microseconds(100));
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto actual_duration =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << mode << "持续压力模式: " << duration_seconds << "秒内发送了"
              << total_logs << "条日志" << std::endl;
    std::cout << "平均每秒处理日志数: "
              << (total_logs * 1000.0) / actual_duration.count() << " 条/秒"
              << std::endl;

    if (async) {
        std::cout << "等待异步日志处理完成..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(5));
        logger.flush();
    }
}

// 高耗时场景：多线程高并发测试
void test_high_concurrency(yiicelogkit::core::base_logger& logger, bool async) {
    std::string mode = async ? "异步" : "同步";
    if (!async) {
        logger.set_async(false);
    } else {
        logger.set_async(true);
    }

    std::cout << "\n=== 高耗时场景：" << mode
              << "多线程高并发测试 ===" << std::endl;

    const int thread_count = 16;       // 高并发线程数
    const int logs_per_thread = 5000;  // 每个线程发送5000条日志

    std::vector<std::thread> threads;

    auto start = std::chrono::high_resolution_clock::now();

    for (int t = 0; t < thread_count; ++t) {
        threads.emplace_back([&logger, t, logs_per_thread, mode]() {
            for (int i = 0; i < logs_per_thread; ++i) {
                logger.info("高并发" + mode + "日志 - 线程" +
                            std::to_string(t) + " - 消息 #" +
                            std::to_string(i));
            }
        });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    int total_logs = thread_count * logs_per_thread;
    std::cout << mode << "高并发模式: " << thread_count << "线程共发送"
              << total_logs << "条日志，耗时: " << duration.count() << " 毫秒"
              << std::endl;
    std::cout << "平均每秒处理日志数: "
              << (total_logs * 1000.0) / duration.count() << " 条/秒"
              << std::endl;
    std::cout << "平均每线程每秒处理: "
              << (logs_per_thread * 1000.0) / duration.count() << " 条/秒"
              << std::endl;

    if (async) {
        std::cout << "等待异步日志处理完成..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(10));
        logger.flush();
    }
}

int main() {
    std::cout << "=== YIiceLogKit 异步日志测试程序 ===" << std::endl;

    // 创建日志记录器 - 使用默认的控制台输出
    yiicelogkit::core::base_logger logger(yiicelogkit::core::log_level::info);

    logger.add_sink(std::make_shared<yiicelogkit::sink::file_sink<1024>>(
        std::make_shared<yiicelogkit::formatter::text_formatter>(),
        "async_log.log", "logs"));

    try {
        // 基本同步 vs 异步性能测试
        const int log_count = 100;
        test_sync_logging(logger, log_count);
        test_async_logging(logger, log_count);

        // 多线程性能测试
        const int thread_count = 4;
        const int logs_per_thread = 50;

        // 测试同步多线程
        test_multithread_logging(logger, false, thread_count, logs_per_thread);

        // 测试异步多线程
        test_multithread_logging(logger, true, thread_count, logs_per_thread);

        // 实时日志效果演示
        std::cout << "\n=== 实时日志效果演示 ===" << std::endl;
        std::cout << "每0.1秒发送一条日志，同时执行其他任务..." << std::endl;

        logger.set_async(true);
        for (int i = 0; i < 10; ++i) {
            logger.info("实时异步日志消息 #" + std::to_string(i));
            std::cout << "主线程继续执行其他任务... (" << i << "/10)"
                      << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        std::cout << "\n等待所有异步日志处理完成..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        logger.flush();

        // 执行高耗时场景测试
        std::cout << "\n=== 开始高耗时场景性能测试 ===\n" << std::endl;

        // 大量日志测试
        test_large_volume_logging(logger, false);  // 同步模式
        test_large_volume_logging(logger, true);   // 异步模式

        // 大消息体积测试
        test_large_message_logging(logger, false);  // 同步模式
        test_large_message_logging(logger, true);   // 异步模式

        // 持续压力测试
        test_sustained_pressure(logger, false);  // 同步模式
        test_sustained_pressure(logger, true);   // 异步模式

        // 多线程高并发测试
        test_high_concurrency(logger, false);  // 同步模式
        test_high_concurrency(logger, true);   // 异步模式

        std::cout << "\n=== 所有高耗时场景测试完成 ===" << std::endl;
        std::cout << "\n=== 测试完成 ===" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "测试过程中发生错误: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}