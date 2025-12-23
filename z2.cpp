#include <iostream>
#include <random>
#include <chrono>
#include <fstream>
#include <thread>
#include <mutex>
#include <vector>

using namespace std;

struct Date
{
    long long day;
    long long month;
    long long year;

    bool operator==(const Date& other) const
    {
        return day == other.day && month == other.month && year == other.month;
    }

    bool operator<=(const Date& other) const
    {
        if(year != other.year)
        {
            return year < other.year;
        }
        if(month != other.month)
        {
            return month < other.month;
        }
        return day <= other.day;
    }

    bool operator>=(const Date& other) const
    {
        return other <= *this;
    }
};

struct Woman
{
    string name;
    Date birthDate;
    Date childBirthDate;
};

Date generateDayMonth(std::mt19937 &engine)
{
    std::uniform_int_distribution<int> monthDist(1, 12);
    int month = monthDist(engine);
    int day;
    if(month == 2)
    {
        std::uniform_int_distribution<int> dayDist(1, 28);
        day = dayDist(engine);
    }
    else
    {
        std::uniform_int_distribution<int> dayDist(1, 30);
        day = dayDist(engine);
    }

    return Date{day,month, 0};
}

Date getCurrentDate()
{
    std::time_t now = std::time(0);

    std::tm* localtm = std::localtime(&now);


    return Date{localtm->tm_mday, localtm->tm_mon + 1, localtm->tm_year + 1900};
}

std::ostream& operator<<(std::ostream& o, const Date& date)
{
    o << date.day << "." << date.month << "." << date.year;
    return o;
}

void readDate(Date &date)
{
    cout << "Введите день\n";
    cin >> date.day;
    cout << "Введите месяц\n";
    cin >> date.month;
    cout << "Введите год\n";
    cin >> date.year;
}

void solve(Woman women[], Date &currentDate, Date &start, Date &end, int startIndex, int endIndex
    , double &averageAge, int &solutionCount, mutex &resultLock)
{
    double blockAge = 0;
    int blockCount = 0;
    for(int i = startIndex; i < endIndex; i++)
    {
        if(women[i].childBirthDate >= start && women[i].childBirthDate <= end)
        {
            blockCount++;
            if(Date{women[i].birthDate.day, women[i].birthDate.month, 0} >= Date{currentDate.day, currentDate.month, 0})
            {
                blockAge += currentDate.year - women[i].birthDate.year;
            }
            else
            {
                blockAge += currentDate.year - women[i].birthDate.year - 1;
            }
        }
    }
    resultLock.lock();
    solutionCount += blockCount;
    averageAge += blockAge;
    resultLock.unlock();
}

long int bench(int threadsCount, int womenCount, Woman women[], Date &sd, Date &en, Date &current)
{
    int mCount = 0;
    double averageAge = 0;
    int blockSize = womenCount / threadsCount;
    vector<thread> threads;
    mutex solutionLock;
    auto start = std::chrono::high_resolution_clock::now();
    for(int i = 0; i < threadsCount-1; i++)
    {
        threads.emplace_back(solve, &women[0], ref(current), ref(sd), ref(en)
                            , i*blockSize, (i+1)*blockSize, ref(averageAge), ref(mCount), ref(solutionLock));
    }
    threads.emplace_back(solve, &women[0], ref(current), ref(sd), ref(en)
                            , (threadsCount-1)*blockSize, womenCount, ref(averageAge), ref(mCount), ref(solutionLock));
    for(int i = 0; i < threadsCount; i++)
    {
        threads[i].join();
    }
    averageAge /= mCount;
    auto end = std::chrono::high_resolution_clock::now();
    auto durationMultiThreadBlock = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    printf("%d threads: result - %f, time - %ld nanosec\n", threadsCount, averageAge, durationMultiThreadBlock.count());
    return durationMultiThreadBlock.count();
}

int main()
{
    int threadsCount, womenCount;
    cout << "Введите количество потоков\n";
    cin >> threadsCount;
    std::vector<thread> threads(threadsCount);
    cout << "Введите количество женщин\n";
    cin >> womenCount;
    Woman *women = new Woman[womenCount];
    Date startDate, endDate;
    cout << "Введите начало периода\n";
    readDate(startDate);
    cout << "Введите конец периода\n";
    readDate(endDate);

    if(startDate >= endDate && !(startDate == endDate))
    {
        cout << "Конец периода должен быть позже начала\n";
        return 0;
    }

    std::random_device rd;
    std::mt19937 engine(rd());

    std::uniform_int_distribution<int> yearDist1(1978, 2000);
    std::uniform_int_distribution<int> yearDist2(2020, 2024);

    Date currentDate = getCurrentDate();

    ofstream log("z2log.txt");

    for(int i = 0; i < womenCount; i++)
    {
        women[i].name = "ИМЯ " + std::to_string(i+1);
        women[i].birthDate = generateDayMonth(engine);
        women[i].birthDate.year = yearDist1(engine);

        women[i].childBirthDate = generateDayMonth(engine);
        women[i].childBirthDate.year = yearDist2(engine);

        /*log << women[i].name << "\n";
        log << women[i].birthDate << "\n";
        log << women[i].childBirthDate << "\n";
        log << "------\n";*/
    }
    
    long int one = bench(1, womenCount, women, startDate, endDate, currentDate);
    long int multi = bench(threadsCount, womenCount, women, startDate, endDate, currentDate);
    printf("Разница: %f\n", (double)one / (double)multi);
}