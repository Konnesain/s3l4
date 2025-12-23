#include <iostream>
#include <vector>

using namespace std;

bool getSafeSequence(int processes, int resources, vector<vector<int>> allocated, vector<vector<int>> max
                    ,vector<int> available, vector<int> &result)
{
    result.clear();
    vector<bool> solved(processes, false);

    int safeCount;
    for(safeCount = 0; safeCount < processes; safeCount++)
    {
        bool foundSafe = false;
        for(int i = 0; i < processes; i++)
        {
            if(solved[i])
            {
                continue;
            }
            bool isSafe = true;
            for(int j = 0; j < resources; j++)
            {
                if(available[j] < (max[i][j] - allocated[i][j]))
                {
                    isSafe = false;
                    break;
                }
            }
            if(isSafe)
            {
                solved[i] = true;
                for(int j = 0; j < resources; j++)
                {
                    available[j] += allocated[i][j];
                }
                result.push_back(i);
                foundSafe = true;
                break;
            }
        }
        if(!foundSafe)
        {
            break;
        }
    }
    
    return safeCount == processes;
}

int main()
{
    int processes, resources;
    cout << "Введите количество процессов\n";
    cin >> processes;
    if(processes < 1)
    {
        cout << "Количество процессов должно быть больше 0\n";
        return 0;
    }
    cout << "Введите количество ресурсов\n";
    cin >> resources;
    if(processes < 1)
    {
        cout << "Количество ресурсов должно быть больше 0\n";
        return 0;
    }
    vector<vector<int>> allocated(processes, vector<int>(resources));
    vector<vector<int>> max(processes, vector<int>(resources));
    vector<int> available(resources);
    cout << "Введите максимальные потребности\n";
    for(int i = 0; i < processes; i++)
    {
        cout << "Процесс " << i << ": ";
        for(int j = 0; j < resources; j++)
        {
            cin >> max[i][j];
            if(max[i][j] < 0)
            {
                cout << "\nПотребности не могут быть меньше 0\n";
                return 0;
            }
        }
        cout << "\n";
    }
    cout << "Введите выделенные ресуры\n";
    for(int i = 0; i < processes; i++)
    {
        cout << "Процесс " << i << ": ";
        for(int j = 0; j < resources; j++)
        {
            cin >> allocated[i][j];
            if(allocated[i][j] < 0)
            {
                cout << "\nВыделенные ресурсы не могут быть меньше 0\n";
                return 0;
            }
            if(allocated[i][j] > max[i][j])
            {
                cout << "\nВыделенные ресурсы не могут быть больше потребностей\n";
                return 0;
            }
        }
        cout << "\n";
    }
    cout << "Введите доступные ресуры:\n";
    for(int i = 0; i < resources; i++)
    {
        cin >> available[i];
        if(available[i] < 0)
        {
            cout << "\nДоступные ресурсы не могут быть меньше 0\n";
            return 0;
        }
    }

    std::vector<int> result;
    if(getSafeSequence(processes, resources, allocated, max, available, result))
    {
        cout << "Состояние безопасно\n";
    }
    else
    {
        cout << "Состояние не безопасно\n";
    }

    cout << "Безопасная последовательность: ";
    for(int i = 0; i < result.size(); i++)
    {
        cout << "процесс" << result[i];
        if(i != (result.size() - 1))
        {
            cout << " -> ";
        }
        else
        {
            cout << "\n";
        }
    }
}