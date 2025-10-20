// Advanced Concurrency in C++
// Futures, promises, async, atomics, condition variables, and more
#include <iostream>
#include <thread>
#include <mutex>
#include <future>
#include <atomic>
#include <condition_variable>
#include <queue>
#include <functional>
#include <chrono>
#include <vector>

using namespace std;
using namespace std::chrono_literals;

// =========================
// ASYNC AND FUTURE
// =========================

int computeValue(int x) {
    cout << "Computing value in thread " << this_thread::get_id() << endl;
    this_thread::sleep_for(1s);
    return x * x;
}

void asyncBasics() {
    cout << "\n=== ASYNC AND FUTURE BASICS ===" << endl;

    // Async with automatic policy
    future<int> fut1 = async(computeValue, 10);
    cout << "Doing other work while computation runs..." << endl;
    cout << "Result: " << fut1.get() << endl; // Blocks until ready

    // Async with launch::async (guaranteed new thread)
    future<int> fut2 = async(launch::async, computeValue, 5);
    cout << "Result: " << fut2.get() << endl;

    // Async with launch::deferred (lazy evaluation)
    future<int> fut3 = async(launch::deferred, computeValue, 7);
    cout << "Computation hasn't started yet..." << endl;
    cout << "Result: " << fut3.get() << endl; // Executes now

    // Using lambda with async
    auto fut4 = async(launch::async, [](int a, int b) {
        return a + b;
    }, 10, 20);
    cout << "Lambda result: " << fut4.get() << endl;
}

void futureStatus() {
    cout << "\n=== FUTURE STATUS ===" << endl;

    auto fut = async(launch::async, []() {
        this_thread::sleep_for(2s);
        return 42;
    });

    // Check status without blocking
    while (fut.wait_for(500ms) != future_status::ready) {
        cout << "Still waiting..." << endl;
    }

    cout << "Result is ready: " << fut.get() << endl;
}

// =========================
// PROMISE AND FUTURE
// =========================

void promiseBasics() {
    cout << "\n=== PROMISE AND FUTURE ===" << endl;

    promise<int> prom;
    future<int> fut = prom.get_future();

    thread t([&prom]() {
        cout << "Thread working..." << endl;
        this_thread::sleep_for(1s);
        prom.set_value(42); // Fulfill the promise
    });

    cout << "Waiting for result..." << endl;
    cout << "Result: " << fut.get() << endl;

    t.join();
}

void promiseWithException() {
    cout << "\n=== PROMISE WITH EXCEPTION ===" << endl;

    promise<int> prom;
    future<int> fut = prom.get_future();

    thread t([&prom]() {
        try {
            throw runtime_error("Something went wrong!");
        } catch (...) {
            prom.set_exception(current_exception());
        }
    });

    try {
        cout << "Waiting for result..." << endl;
        cout << "Result: " << fut.get() << endl;
    } catch (const exception& e) {
        cout << "Caught exception: " << e.what() << endl;
    }

    t.join();
}

// =========================
// ATOMIC OPERATIONS
// =========================

void atomicBasics() {
    cout << "\n=== ATOMIC OPERATIONS ===" << endl;

    atomic<int> counter(0);

    auto increment = [&counter]() {
        for (int i = 0; i < 1000; i++) {
            counter++; // Atomic increment
        }
    };

    thread t1(increment);
    thread t2(increment);
    thread t3(increment);

    t1.join();
    t2.join();
    t3.join();

    cout << "Counter value: " << counter << endl; // Always 3000

    // Atomic operations
    atomic<int> value(100);
    cout << "Original value: " << value << endl;

    value.store(200);
    cout << "After store: " << value.load() << endl;

    int old = value.exchange(300);
    cout << "After exchange, old value: " << old << ", new value: " << value << endl;

    // Compare and exchange
    int expected = 300;
    bool success = value.compare_exchange_strong(expected, 400);
    cout << "Compare-exchange success: " << success << ", value: " << value << endl;
}

void atomicFlags() {
    cout << "\n=== ATOMIC FLAGS ===" << endl;

    atomic_flag flag = ATOMIC_FLAG_INIT;

    cout << "Flag test_and_set: " << flag.test_and_set() << endl;
    cout << "Flag test_and_set again: " << flag.test_and_set() << endl;

    flag.clear();
    cout << "After clear, test_and_set: " << flag.test_and_set() << endl;
}

// =========================
// CONDITION VARIABLES
// =========================

void conditionVariableBasics() {
    cout << "\n=== CONDITION VARIABLES ===" << endl;

    mutex mtx;
    condition_variable cv;
    bool ready = false;
    int data = 0;

    thread producer([&]() {
        this_thread::sleep_for(1s);
        {
            lock_guard<mutex> lock(mtx);
            data = 42;
            ready = true;
        }
        cv.notify_one();
        cout << "Producer: data produced" << endl;
    });

    thread consumer([&]() {
        unique_lock<mutex> lock(mtx);
        cv.wait(lock, [&]{ return ready; });
        cout << "Consumer: received data = " << data << endl;
    });

    producer.join();
    consumer.join();
}

// Producer-Consumer with queue
void producerConsumerExample() {
    cout << "\n=== PRODUCER-CONSUMER PATTERN ===" << endl;

    queue<int> dataQueue;
    mutex mtx;
    condition_variable cv;
    bool finished = false;

    thread producer([&]() {
        for (int i = 1; i <= 5; i++) {
            this_thread::sleep_for(200ms);
            {
                lock_guard<mutex> lock(mtx);
                dataQueue.push(i);
                cout << "Produced: " << i << endl;
            }
            cv.notify_one();
        }
        {
            lock_guard<mutex> lock(mtx);
            finished = true;
        }
        cv.notify_all();
    });

    thread consumer([&]() {
        while (true) {
            unique_lock<mutex> lock(mtx);
            cv.wait(lock, [&]{ return !dataQueue.empty() || finished; });

            while (!dataQueue.empty()) {
                int value = dataQueue.front();
                dataQueue.pop();
                lock.unlock();
                cout << "Consumed: " << value << endl;
                lock.lock();
            }

            if (finished && dataQueue.empty()) {
                break;
            }
        }
    });

    producer.join();
    consumer.join();
}

// =========================
// THREAD POOL
// =========================

class ThreadPool {
private:
    vector<thread> threads;
    queue<function<void()>> tasks;
    mutex queueMutex;
    condition_variable condition;
    bool stop;

public:
    ThreadPool(size_t numThreads) : stop(false) {
        for (size_t i = 0; i < numThreads; i++) {
            threads.emplace_back([this] {
                while (true) {
                    function<void()> task;
                    {
                        unique_lock<mutex> lock(queueMutex);
                        condition.wait(lock, [this] {
                            return stop || !tasks.empty();
                        });

                        if (stop && tasks.empty()) {
                            return;
                        }

                        task = move(tasks.front());
                        tasks.pop();
                    }
                    task();
                }
            });
        }
    }

    ~ThreadPool() {
        {
            unique_lock<mutex> lock(queueMutex);
            stop = true;
        }
        condition.notify_all();
        for (thread& t : threads) {
            t.join();
        }
    }

    template<class F>
    void enqueue(F&& f) {
        {
            unique_lock<mutex> lock(queueMutex);
            tasks.emplace(forward<F>(f));
        }
        condition.notify_one();
    }
};

void threadPoolExample() {
    cout << "\n=== THREAD POOL ===" << endl;

    ThreadPool pool(4);

    for (int i = 1; i <= 8; i++) {
        pool.enqueue([i] {
            cout << "Task " << i << " executing on thread "
                 << this_thread::get_id() << endl;
            this_thread::sleep_for(500ms);
        });
    }

    this_thread::sleep_for(5s); // Wait for tasks to complete
}

// =========================
// SHARED MUTEX (Reader-Writer Lock)
// =========================

void sharedMutexExample() {
    cout << "\n=== SHARED MUTEX (C++17) ===" << endl;

    shared_mutex mtx;
    int sharedData = 0;

    auto reader = [&](int id) {
        for (int i = 0; i < 3; i++) {
            shared_lock<shared_mutex> lock(mtx);
            cout << "Reader " << id << " reads: " << sharedData << endl;
            this_thread::sleep_for(100ms);
        }
    };

    auto writer = [&](int id) {
        for (int i = 0; i < 2; i++) {
            unique_lock<shared_mutex> lock(mtx);
            sharedData++;
            cout << "Writer " << id << " writes: " << sharedData << endl;
            this_thread::sleep_for(200ms);
        }
    };

    thread r1(reader, 1);
    thread r2(reader, 2);
    thread w1(writer, 1);

    r1.join();
    r2.join();
    w1.join();
}

// =========================
// SCOPED LOCK (C++17)
// =========================

void scopedLockExample() {
    cout << "\n=== SCOPED LOCK (C++17) ===" << endl;

    mutex mtx1, mtx2;

    auto task = [&](int id) {
        // Locks multiple mutexes without deadlock
        scoped_lock lock(mtx1, mtx2);
        cout << "Task " << id << " acquired both locks" << endl;
        this_thread::sleep_for(100ms);
    };

    thread t1(task, 1);
    thread t2(task, 2);

    t1.join();
    t2.join();
}

// =========================
// PACKAGED TASK
// =========================

void packagedTaskExample() {
    cout << "\n=== PACKAGED TASK ===" << endl;

    packaged_task<int(int, int)> task([](int a, int b) {
        cout << "Task executing..." << endl;
        this_thread::sleep_for(1s);
        return a + b;
    });

    future<int> result = task.get_future();

    thread t(move(task), 10, 20);

    cout << "Waiting for task result..." << endl;
    cout << "Result: " << result.get() << endl;

    t.join();
}

// =========================
// SHARED FUTURE
// =========================

void sharedFutureExample() {
    cout << "\n=== SHARED FUTURE ===" << endl;

    promise<int> prom;
    shared_future<int> fut = prom.get_future().share();

    auto waiter = [](shared_future<int> f, int id) {
        cout << "Thread " << id << " waiting..." << endl;
        cout << "Thread " << id << " got result: " << f.get() << endl;
    };

    thread t1(waiter, fut, 1);
    thread t2(waiter, fut, 2);
    thread t3(waiter, fut, 3);

    this_thread::sleep_for(1s);
    prom.set_value(42);

    t1.join();
    t2.join();
    t3.join();
}

// =========================
// MEMORY ORDERING
// =========================

void memoryOrderingExample() {
    cout << "\n=== MEMORY ORDERING ===" << endl;

    atomic<int> x(0);
    atomic<int> y(0);

    // Sequentially consistent (default)
    x.store(1, memory_order_seq_cst);
    int val = y.load(memory_order_seq_cst);

    cout << "Demonstrated memory ordering (see code)" << endl;
    cout << "memory_order_seq_cst: Strongest ordering" << endl;
    cout << "memory_order_acquire/release: Common for synchronization" << endl;
    cout << "memory_order_relaxed: Weakest ordering, only atomicity" << endl;
}

// =========================
// CALL ONCE
// =========================

once_flag flag;

void initResource() {
    cout << "Initializing resource (called once)" << endl;
}

void callOnceExample() {
    cout << "\n=== CALL ONCE ===" << endl;

    auto task = []() {
        call_once(flag, initResource);
        cout << "Task completed in thread " << this_thread::get_id() << endl;
    };

    thread t1(task);
    thread t2(task);
    thread t3(task);

    t1.join();
    t2.join();
    t3.join();
}

// =========================
// MAIN FUNCTION
// =========================

void advancedConcurrency() {
    asyncBasics();
    futureStatus();
    promiseBasics();
    promiseWithException();
    atomicBasics();
    atomicFlags();
    conditionVariableBasics();
    producerConsumerExample();
    threadPoolExample();
    sharedMutexExample();
    scopedLockExample();
    packagedTaskExample();
    sharedFutureExample();
    memoryOrderingExample();
    callOnceExample();

    cout << "\n=== ALL ADVANCED CONCURRENCY EXAMPLES COMPLETED ===" << endl;
}
