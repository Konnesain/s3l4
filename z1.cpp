#include <iostream>
#include <thread>
#include <vector>
#include <random>
#include <chrono>
#include <mutex>
#include <semaphore>
#include <atomic>
#include <condition_variable>
#include <string>
#include <barrier>

using namespace std;

class SpinLock
{
private:
    atomic_flag flag = ATOMIC_FLAG_INIT;
public:
    void lock()
    {
        while (flag.test_and_set(memory_order_acquire))
        {

        }
    }
    void unlock()
    {
        flag.clear(memory_order_release);
    }
};

class SpinWait
{
private:
    atomic_flag flag = ATOMIC_FLAG_INIT;
public:
    void lock()
    {
        while (flag.test_and_set(memory_order_acquire))
        {
            this_thread::yield();
        }
    }
    void unlock()
    {
        flag.clear(memory_order_release);
    }
};

class Monitor
{
private:
    mutex mtx;
    condition_variable cv;
    bool ready = false;
public:
    void enter()
    {
        unique_lock<mutex> lock(mtx);
        cv.wait(lock, [this] { return !ready; });
        ready = true;
    }
    void leave()
    {
        lock_guard<mutex> lock(mtx);
        ready = false;
        cv.notify_one();
    }
};

void mutexThread(char c, int charCount, vector<char> &chars, mutex &m)
{
    for (int i = 0; i < charCount; i++)
    {
        m.lock();
        chars.push_back(c);
        m.unlock();
    }
}

void semaphoreThread(char c, int charCount, vector<char> &chars, binary_semaphore &sem)
{
    for (int i = 0; i < charCount; i++)
    {
        sem.acquire();
        chars.push_back(c);
        sem.release();
    }
}

void barrierThread(int threadId, char c, int charCount, vector<char> chars[], barrier<> &bar)
{
    for (int i = 0; i < charCount; i++)
    {
        bar.arrive_and_wait();
        chars[threadId].push_back(c);
    }
}

void spinlockThread(char c, int charCount, vector<char> &chars, SpinLock &sl)
{
    for (int i = 0; i < charCount; i++)
    {
        sl.lock();
        chars.push_back(c);
        sl.unlock();
    }
}

void spinwaitThread(char c, int charCount, vector<char> &chars, SpinWait&sw)
{
    for (int i = 0; i < charCount; i++)
    {
        sw.lock();
        chars.push_back(c);
        sw.unlock();
    }
}

void monitorThread(char c, int charCount, vector<char> &chars, Monitor &mon)
{
    for (int i = 0; i < charCount; i++)
    {
        mon.enter();
        chars.push_back(c);
        mon.leave();
    }
}

long int benchMutex(int threadCount, int charCount, char threadChars[])
{
    vector<thread> threads;
    vector<char> shared;
    mutex m;
    auto start = chrono::high_resolution_clock::now();
    for(int i = 0; i < threadCount; i++)
    {
        threads.emplace_back(mutexThread, threadChars[i], charCount, ref(shared), ref(m));
    }
    for(int i = 0; i < threadCount; i++)
    {
        threads[i].join();
    }
    auto end = chrono::high_resolution_clock::now();

    auto time = duration_cast<chrono::milliseconds>(end - start);
    return time.count();
}

long int benchSemaphore(int threadCount, int charCount, char threadChars[])
{
    vector<thread> threads;
    vector<char> shared;
    std::binary_semaphore sem(1);
    auto start = chrono::high_resolution_clock::now();
    for(int i = 0; i < threadCount; i++)
    {
        threads.emplace_back(semaphoreThread, threadChars[i], charCount, ref(shared), ref(sem));
    }
    for(int i = 0; i < threadCount; i++)
    {
        threads[i].join();
    }
    auto end = chrono::high_resolution_clock::now();

    auto time = duration_cast<chrono::milliseconds>(end - start);
    return time.count();
}

long int benchBarrier(int threadCount, int charCount, char threadChars[])
{
    vector<thread> threads;
    vector<char> shared[threadCount];
    barrier<> bar(threadCount);
    auto start = chrono::high_resolution_clock::now();
    for(int i = 0; i < threadCount; i++)
    {
        threads.emplace_back(barrierThread, i, threadChars[i], charCount, &shared[0], ref(bar));
    }
    for(int i = 0; i < threadCount; i++)
    {
        threads[i].join();
    }
    auto end = chrono::high_resolution_clock::now();

    auto time = duration_cast<chrono::milliseconds>(end - start);
    return time.count();
}

long int benchSpinLock(int threadCount, int charCount, char threadChars[])
{
    vector<thread> threads;
    vector<char> shared;
    SpinLock sl;
    auto start = chrono::high_resolution_clock::now();
    for(int i = 0; i < threadCount; i++)
    {
        threads.emplace_back(spinlockThread, threadChars[i], charCount, ref(shared), ref(sl));
    }
    for(int i = 0; i < threadCount; i++)
    {
        threads[i].join();
    }
    auto end = chrono::high_resolution_clock::now();

    auto time = duration_cast<chrono::milliseconds>(end - start);
    return time.count();
}

long int benchSpinWait(int threadCount, int charCount, char threadChars[])
{
    vector<thread> threads;
    vector<char> shared;
    SpinWait sw;
    auto start = chrono::high_resolution_clock::now();
    for(int i = 0; i < threadCount; i++)
    {
        threads.emplace_back(spinwaitThread, threadChars[i], charCount, ref(shared), ref(sw));
    }
    for(int i = 0; i < threadCount; i++)
    {
        threads[i].join();
    }
    auto end = chrono::high_resolution_clock::now();

    auto time = duration_cast<chrono::milliseconds>(end - start);
    return time.count();
}

long int benchMonitor(int threadCount, int charCount, char threadChars[])
{
    vector<thread> threads;
    vector<char> shared;
    Monitor mon;
    auto start = chrono::high_resolution_clock::now();
    for(int i = 0; i < threadCount; i++)
    {
        threads.emplace_back(monitorThread, threadChars[i], charCount, ref(shared), ref(mon));
    }
    for(int i = 0; i < threadCount; i++)
    {
        threads[i].join();
    }
    auto end = chrono::high_resolution_clock::now();

    auto time = duration_cast<chrono::milliseconds>(end - start);
    return time.count();
}

int main()
{
    int threadCount;
    cout << "Введите количество потоков\n";
    cin >> threadCount;
    if(threadCount < 1)
    {
        cout << "Количество потоков должно быть больше 0\n";
    }
    int charCount;
    cout << "Введите количество символов на поток\n";
    cin >> charCount;
    if(charCount < 1)
    {
        cout << "Количество символов должно быть больше 0\n";
    }

    char threadChars[threadCount];
    std::random_device dev;
    std::mt19937 rng(dev());
    uniform_int_distribution<char> dist(33, 126);
    for(int i = 0; i < threadCount; i++)
    {
        threadChars[i] = dist(rng);
    }

    printf("mutex: %ld millisec\n", benchMutex(threadCount, charCount, threadChars));
    printf("semaphore: %ld millisec\n", benchSemaphore(threadCount, charCount, threadChars));
    printf("barrier: %ld millisec\n", benchBarrier(threadCount, charCount, threadChars));
    printf("spinlock: %ld millisec\n", benchSpinLock(threadCount, charCount, threadChars));
    printf("spinwait: %ld millisec\n", benchSpinLock(threadCount, charCount, threadChars));
    printf("monitor: %ld millisec\n", benchMonitor(threadCount, charCount, threadChars));

    return 0;
}