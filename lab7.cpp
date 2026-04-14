#include "lab7.h"
#include <iostream>
#include <iomanip>
#include <map>
#include <queue>
#include <math.h>

using namespace std;

void Scheduler::execute()
{
    for (int i = 0; i < schedulongPoliceis.size(); i++)
    {
        clearTables();
        if (schedulongPoliceis[i].first == 1)
        {
            FCFS();
            if (type == "trace")
                trace(1, -1);
            else
                stats(1, -1);
        }
        else if (schedulongPoliceis[i].first == 2)
        {
            RR(schedulongPoliceis[i].second);
            if (type == "trace")
                trace(2, schedulongPoliceis[i].second);
            else
                stats(2, schedulongPoliceis[i].second);
        }
        else if (schedulongPoliceis[i].first == 3)
        {
            SPN();
            if (type == "trace")
                trace(3, -1);
            else
                stats(3, -1);
        }
        else if (schedulongPoliceis[i].first == 4)
        {
            SRT();
            if (type == "trace")
                trace(4, -1);
            else
                stats(4, -1);
        }
        else if (schedulongPoliceis[i].first == 5)
        {
            HRRN();
            if (type == "trace")
                trace(5, -1);
            else
                stats(5, -1);
        }
        else if (schedulongPoliceis[i].first == 6)
        {
            FB1();
            if (type == "trace")
                trace(6, -1);
            else
                stats(6, -1);
        }
        else if (schedulongPoliceis[i].first == 7)
        {
            FB2i();
            if (type == "trace")
                trace(7, -1);
            else
                stats(7, -1);
        }
        else if (schedulongPoliceis[i].first == 8)
        {
            AGE(schedulongPoliceis[i].second);
            if (type == "trace")
                trace(8, -1);
        }
    }
}
void Scheduler::trace(int policy, int argument)
{
    if (policy == 1)
    {
        cout << "FCFS  ";
        printHeader();
        cout << '\n';
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 2)
    {
        if (argument > 10)
            cout << "RR-" << argument << " ";
        else
            cout << "RR-" << argument << "  ";
        printHeader();
        cout << '\n';
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 3)
    {
        cout << "SPN   ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 4)
    {
        cout << "SRT   ";
        printHeader();
        cout << '\n';
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 5)
    {
        cout << "HRRN  ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 6)
    {
        cout << "FB-1  ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 7)
    {
        cout << "FB-2i ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 8)
    {
        cout << "Aging ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
}
void Scheduler::stats(int policy, int argument)
{
    if (policy == 1)
    {
        cout << "FCFS" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 2)
    {
        cout << "RR-" << argument << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 3)
    {
        cout << "SPN" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 4)
    {
        cout << "SRT" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 5)
    {
        cout << "HRRN" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 6)
    {
        cout << "FB-1" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 7)
    {
        cout << "FB-2i" << endl;
        printStats();
        cout << '\n';
    }
}
void Scheduler::FCFS()
{
    for (int time = 0; time < maxSeconds; time++)
    {
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (time == processes[i].arrivalTime)
            {
                readyQueue.push(processes[i]);
            }
        }

        if (!processorBusy && !readyQueue.empty())
        {
            currentProcess = readyQueue.front();
            readyQueue.pop();
            processorBusy = true;
        }

        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (time >= processes[i].arrivalTime && processes[i].remainingTime > 0 && processes[i].processName != currentProcess.processName)
            {
                processes[i].processState = '.';
            }
            else if (time >= processes[i].arrivalTime && processes[i].remainingTime > 0 && processes[i].processName == currentProcess.processName)
            {
                processes[i].processState = '*';
            }
            *(processesPrintingArray + processes[i].id * maxSeconds + time) = processes[i].processState;
        }

        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].processName == currentProcess.processName && processes[i].remainingTime > 0)
            {
                processes[i].remainingTime--;
                if (processes[i].remainingTime == 0)
                {
                    currentProcess.remainingTime = 0;
                    processes[i].processState = ' ';
                    processes[i].finishTime = time + 1;
                    processes[i].turnAroundTime = processes[i].finishTime - processes[i].arrivalTime;
                    processes[i].NormTurnTime = processes[i].turnAroundTime / processes[i].serveTime;
                }
                break;
            }
        }

        if (currentProcess.remainingTime == 0)
            processorBusy = false;
    }
}

void Scheduler::RR(int quantum)
{
    for (int time = 0; time < maxSeconds; time++)
    {
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (time == processes[i].arrivalTime)
            {
                if (!processorBusy && readyQueue.empty())
                {
                    currentProcess = processes[i];
                    currentProcess.q = quantum;
                    processorBusy = true;
                }
                else
                    readyQueue.push(processes[i]);
                break;
            }
        }

        if (!processorBusy && !readyQueue.empty())
        {
            currentProcess = readyQueue.front();
            readyQueue.pop();
            currentProcess.q = quantum;
            processorBusy = true;
        }
        else if (processorBusy && currentProcess.q == 0)
        {
            for (int i = 0; i < numberOfProcesses; i++)
            {
                if (processes[i].processName == currentProcess.processName && processes[i].remainingTime > 0)
                {
                    readyQueue.push(currentProcess);
                    break;
                }
            }
            if (!readyQueue.empty())
            {
                currentProcess = readyQueue.front();
                readyQueue.pop();
            }
            currentProcess.q = quantum;
        }

        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (time >= processes[i].arrivalTime && processes[i].remainingTime > 0 && processes[i].processName != currentProcess.processName)
            {
                processes[i].processState = '.';
            }
            else if (time >= processes[i].arrivalTime && processes[i].remainingTime > 0 && processes[i].processName == currentProcess.processName)
            {
                processes[i].processState = '*';
            }
            *(processesPrintingArray + processes[i].id * maxSeconds + time) = processes[i].processState;
        }

        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].processName == currentProcess.processName && processes[i].remainingTime > 0)
            {
                processes[i].remainingTime--;
                if (processes[i].remainingTime == 0)
                {
                    currentProcess.remainingTime = 0;
                    processes[i].processState = ' ';
                    processes[i].finishTime = time + 1;
                    processes[i].turnAroundTime = processes[i].finishTime - processes[i].arrivalTime;
                    processes[i].NormTurnTime = processes[i].turnAroundTime / processes[i].serveTime;
                }
                break;
            }
        }

        currentProcess.q--;
        if (currentProcess.remainingTime == 0)
            processorBusy = false;
    }
}

void Scheduler::SPN()
{
    for (int time = 0; time < maxSeconds; time++)
    {
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (time == processes[i].arrivalTime)
            {
                readyPriorityQueue.push(make_pair(-processes[i].serveTime, processes[i].id));
            }
        }

        if (!processorBusy && !readyPriorityQueue.empty())
        {
            currentProcess = processes[readyPriorityQueue.top().second];
            readyPriorityQueue.pop();
            processorBusy = true;
        }

        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (time >= processes[i].arrivalTime && processes[i].remainingTime > 0 && processes[i].processName != currentProcess.processName)
            {
                processes[i].processState = '.';
            }
            else if (time >= processes[i].arrivalTime && processes[i].remainingTime > 0 && processes[i].processName == currentProcess.processName)
            {
                processes[i].processState = '*';
            }
            *(processesPrintingArray + processes[i].id * maxSeconds + time) = processes[i].processState;
        }

        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].processName == currentProcess.processName && processes[i].remainingTime > 0)
            {
                processes[i].remainingTime--;
                if (processes[i].remainingTime == 0)
                {
                    currentProcess.remainingTime = 0;
                    processes[i].processState = ' ';
                    processes[i].finishTime = time + 1;
                    processes[i].turnAroundTime = processes[i].finishTime - processes[i].arrivalTime;
                    processes[i].NormTurnTime = processes[i].turnAroundTime / processes[i].serveTime;
                }
                break;
            }
        }

        if (currentProcess.remainingTime == 0)
            processorBusy = false;
    }
}

void Scheduler::SRT()
{
    for (int time = 0; time < maxSeconds; time++)
    {
        // Block 1
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (time == processes[i].arrivalTime)
            {
                readyPriorityQueue.push(make_pair(-processes[i].remainingTime, -processes[i].arrivalTime * 100 - processes[i].id));
            }
        }
        //

        if (!readyPriorityQueue.empty())
        {
            int index = -(int(readyPriorityQueue.top().second) % 100);
            float shortestRemaining = processes[index].remainingTime;
            if (!processorBusy)
            {
                currentProcess = processes[index];
                readyPriorityQueue.pop();
                processorBusy = true;
            }
            else if (currentProcess.remainingTime > shortestRemaining)
            {
                readyPriorityQueue.push(make_pair(-currentProcess.remainingTime, -currentProcess.arrivalTime * 100 - currentProcess.id));
                currentProcess = processes[index];
                readyPriorityQueue.pop();
            }
            else if (currentProcess.remainingTime == shortestRemaining && currentProcess.arrivalTime > processes[index].arrivalTime)
            {
                readyPriorityQueue.push(make_pair(-currentProcess.remainingTime, -currentProcess.arrivalTime * 100 - currentProcess.id));
                currentProcess = processes[index];
                readyPriorityQueue.pop();
            }
        }

        // Block 2
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (time >= processes[i].arrivalTime && processes[i].remainingTime > 0 && processes[i].processName != currentProcess.processName)
            {
                processes[i].processState = '.';
            }
            else if (time >= processes[i].arrivalTime && processes[i].remainingTime > 0 && processes[i].processName == currentProcess.processName)
            {
                processes[i].processState = '*';
            }
            *(processesPrintingArray + processes[i].id * maxSeconds + time) = processes[i].processState;
        }
        //

        // Block 3
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].processName == currentProcess.processName && processes[i].remainingTime > 0)
            {
                processes[i].remainingTime--;
                currentProcess.remainingTime = processes[i].remainingTime;
                if (processes[i].remainingTime == 0)
                {
                    processes[i].processState = ' ';
                    processes[i].finishTime = time + 1;
                    processes[i].turnAroundTime = processes[i].finishTime - processes[i].arrivalTime;
                    processes[i].NormTurnTime = processes[i].turnAroundTime / processes[i].serveTime;
                }
                break;
            }
        }
        //

        if (currentProcess.remainingTime == 0)
            processorBusy = false;
    }
}

void Scheduler::HRRN()
{
    for (int time = 0; time < maxSeconds; time++)
    {
        // Block 1
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (time == processes[i].arrivalTime)
            {
                readyPriorityQueue.push(make_pair(processes[i].responseRatio, processes[i].id));
            }
        }
        //

        if (!processorBusy && !readyPriorityQueue.empty())
        {
            currentProcess = processes[readyPriorityQueue.top().second];
            readyPriorityQueue.pop();
            processorBusy = true;
        }

        // Block 2
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (time >= processes[i].arrivalTime && processes[i].remainingTime > 0 && processes[i].processName != currentProcess.processName)
            {
                processes[i].processState = '.';
                processes[i].waitingTime++;
            }
            else if (time >= processes[i].arrivalTime && processes[i].remainingTime > 0 && processes[i].processName == currentProcess.processName)
            {
                processes[i].processState = '*';
            }
            *(processesPrintingArray + processes[i].id * maxSeconds + time) = processes[i].processState;
        }
        //

        // Block 3
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].processName == currentProcess.processName && processes[i].remainingTime > 0)
            {
                processes[i].remainingTime--;
                currentProcess.remainingTime = processes[i].remainingTime;
                if (processes[i].remainingTime == 0)
                {
                    processes[i].processState = ' ';
                    processes[i].finishTime = time + 1;
                    processes[i].turnAroundTime = processes[i].finishTime - processes[i].arrivalTime;
                    processes[i].NormTurnTime = processes[i].turnAroundTime / processes[i].serveTime;
                }
                break;
            }
        }
        //

        if (currentProcess.remainingTime == 0)
            processorBusy = false;
        else
        {
            priority_queue<pair<float, int>> tempQueue;
            while (!readyPriorityQueue.empty())
            {   
                int idx = readyPriorityQueue.top().second;
                readyPriorityQueue.pop();
                processes[idx].waitingTime++;
                processes[idx].responseRatio = (processes[idx].waitingTime + processes[idx].serveTime) / (float)(processes[idx].serveTime);
                tempQueue.push(make_pair(processes[idx].responseRatio, processes[idx].id));
            }
            while (!tempQueue.empty())
            {
                readyPriorityQueue.push(tempQueue.top());
                tempQueue.pop();
            }
        }
    }
}

void Scheduler::FB1()
{
    for (int time = 0; time < maxSeconds; time++)
    {
        // Block 1 - Handle arrivals FIRST
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (time == processes[i].arrivalTime)
            {
                if (FBQueues.empty())
                {
                    queue<Process> newQueue;
                    FBQueues.push_back(newQueue);
                }
                processes[i].FBLevel = 0;
                FBQueues[0].push(processes[i]);
            }
        }
        //

        // Check if there are any processes in queues
        bool hasWaitingProcesses = false;
        for (int i = 0; i < FBQueues.size(); i++)
        {
            if (!FBQueues[i].empty())
            {
                hasWaitingProcesses = true;
                break;
            }
        }

        // Handle quantum expiry - only demote if there are other processes waiting
        if (processorBusy && currentProcess.q == 0 && currentProcess.remainingTime > 0)
        {
            if (hasWaitingProcesses)
            {
                currentProcess.FBLevel++;
                if (currentProcess.FBLevel == FBQueues.size())
                {
                    queue<Process> newQueue;
                    FBQueues.push_back(newQueue);
                }
                FBQueues[currentProcess.FBLevel].push(currentProcess);
                processorBusy = false;
            }
            else
            {
                // Process continues running, reset quantum
                currentProcess.q = 1;
            }
        }

        // Schedule from highest priority queue
        if (!processorBusy)
        {
            for (int i = 0; i < FBQueues.size(); i++)
            {
                if (!FBQueues[i].empty())
                {
                    currentProcess = FBQueues[i].front();
                    FBQueues[i].pop();
                    currentProcess.FBLevel = i;
                    currentProcess.q = 1;
                    processorBusy = true;
                    break;
                }
            }
        }

        // Block 2 - Mark states
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (time >= processes[i].arrivalTime && processes[i].remainingTime > 0 && processes[i].processName != currentProcess.processName)
            {
                processes[i].processState = '.';
            }
            else if (time >= processes[i].arrivalTime && processes[i].remainingTime > 0 && processes[i].processName == currentProcess.processName)
            {
                processes[i].processState = '*';
            }
            *(processesPrintingArray + processes[i].id * maxSeconds + time) = processes[i].processState;
        }
        //

        // Block 3 - Execute
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].processName == currentProcess.processName && processes[i].remainingTime > 0)
            {
                processes[i].remainingTime--;
                currentProcess.remainingTime = processes[i].remainingTime;
                if (processes[i].remainingTime == 0)
                {
                    processes[i].processState = ' ';
                    processes[i].finishTime = time + 1;
                    processes[i].turnAroundTime = processes[i].finishTime - processes[i].arrivalTime;
                    processes[i].NormTurnTime = processes[i].turnAroundTime / processes[i].serveTime;
                }
                break;
            }
        }
        //

        // Decrement quantum
        currentProcess.q--;
        if (currentProcess.remainingTime == 0)
            processorBusy = false;
    }
}

void Scheduler::FB2i()
{
    for (int time = 0; time < maxSeconds; time++)
    {
        // Block 1 - Handle arrivals
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (time == processes[i].arrivalTime)
            {
                if (FBQueues.empty())
                {
                    queue<Process> newQueue;
                    FBQueues.push_back(newQueue);
                }
                processes[i].FBLevel = 0;
                FBQueues[0].push(processes[i]);
            }
        }
        //

        // Check if there are any processes in queues (excluding current running process)
        bool hasWaitingProcesses = false;
        for (int i = 0; i < FBQueues.size(); i++)
        {
            if (!FBQueues[i].empty())
            {
                hasWaitingProcesses = true;
                break;
            }
        }

        // Handle quantum expiry - only demote if there are other processes waiting
        if (processorBusy && currentProcess.q == 0 && currentProcess.remainingTime > 0)
        {
            if (hasWaitingProcesses)
            {
                currentProcess.FBLevel++;
                if (currentProcess.FBLevel == FBQueues.size())
                {
                    queue<Process> newQueue;
                    FBQueues.push_back(newQueue);
                }
                FBQueues[currentProcess.FBLevel].push(currentProcess);
                processorBusy = false;
            }
            else
            {
                // Process continues running, reset quantum
                currentProcess.q = (int)pow(2, currentProcess.FBLevel);
            }
        }

        // Schedule from highest priority queue
        if (!processorBusy)
        {
            for (int i = 0; i < FBQueues.size(); i++)
            {
                if (!FBQueues[i].empty())
                {
                    currentProcess = FBQueues[i].front();
                    FBQueues[i].pop();
                    currentProcess.FBLevel = i;
                    currentProcess.q = (int)pow(2, currentProcess.FBLevel);
                    processorBusy = true;
                    break;
                }
            }
        }

        // Block 2 - Mark states
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (time >= processes[i].arrivalTime && processes[i].remainingTime > 0 && processes[i].processName != currentProcess.processName)
            {
                processes[i].processState = '.';
            }
            else if (time >= processes[i].arrivalTime && processes[i].remainingTime > 0 && processes[i].processName == currentProcess.processName)
            {
                processes[i].processState = '*';
            }
            *(processesPrintingArray + processes[i].id * maxSeconds + time) = processes[i].processState;
        }
        //

        // Block 3 - Execute
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processes[i].processName == currentProcess.processName && processes[i].remainingTime > 0)
            {
                processes[i].remainingTime--;
                currentProcess.remainingTime = processes[i].remainingTime;
                if (processes[i].remainingTime == 0)
                {
                    processes[i].processState = ' ';
                    processes[i].finishTime = time + 1;
                    processes[i].turnAroundTime = processes[i].finishTime - processes[i].arrivalTime;
                    processes[i].NormTurnTime = processes[i].turnAroundTime / processes[i].serveTime;
                }
                break;
            }
        }
        //

        // Decrement quantum
        currentProcess.q--;
        if (currentProcess.remainingTime == 0)
            processorBusy = false;
    }
}

void Scheduler::AGE(int quantum)
{
    for (int time = 0; time < maxSeconds; time++)
    {
        // 1. Handle process arrivals
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (time == processes[i].arrivalTime)
            {
                processes[i].currentPriority = processes[i].priority;
                readyQueue.push(processes[i]);
                break;
            }
        }

        // 2. Aging step (increase priority of waiting processes)
        if ((processorBusy && currentProcess.q == 0) || (!processorBusy))
        {
            queue<Process> tempQueue;
            while (!readyQueue.empty())
            {
                Process temp = readyQueue.front();
                readyQueue.pop();
                processes[temp.id].currentPriority++;
                temp.currentPriority = processes[temp.id].currentPriority;
                tempQueue.push(temp);
            }
            while (!tempQueue.empty())
            {
                readyQueue.push(tempQueue.front());
                tempQueue.pop();
            }
            
            // If current process quantum expired, reset its priority and re-queue
            if (processorBusy && currentProcess.remainingTime > 0)
            {
                processes[currentProcess.id].currentPriority = processes[currentProcess.id].priority;
                currentProcess.currentPriority = processes[currentProcess.id].currentPriority;
                readyQueue.push(currentProcess);
                processorBusy = false;
            }
        }

        // 3. Scheduling
        if (!processorBusy && !readyQueue.empty())
        {
            // Find and remove highest priority process (arrival time for ties - FCFS)
            queue<Process> tempQueue;
            Process highest;
            bool first = true;
            
            while (!readyQueue.empty())
            {
                Process temp = readyQueue.front();
                readyQueue.pop();
                if (first || temp.currentPriority > highest.currentPriority ||
                    (temp.currentPriority == highest.currentPriority && temp.arrivalTime < highest.arrivalTime))
                {
                    if (!first)
                    {
                        tempQueue.push(highest);
                    }
                    highest = temp;
                    first = false;
                }
                else
                {
                    tempQueue.push(temp);
                }
            }
            
            while (!tempQueue.empty())
            {
                readyQueue.push(tempQueue.front());
                tempQueue.pop();
            }
            
            currentProcess = highest;
            currentProcess.q = quantum;
            processorBusy = true;
        }

        // 4. Process state marking
        for (int i = 0; i < numberOfProcesses; i++)
        {
            if (processorBusy && processes[i].processName == currentProcess.processName)
            {
                processes[i].processState = '*';
            }
            else if (time >= processes[i].arrivalTime)
            {
                processes[i].processState = '.';
            }
            *(processesPrintingArray + processes[i].id * maxSeconds + time) = processes[i].processState;
        }

        // 5. Execute (no finish condition for AGE - processes run indefinitely)
        if (processorBusy)
        {
            currentProcess.q--;
        }
    }
}

void Scheduler::printTracing()
{
    for (int process = 0; process < numberOfProcesses; process++)
    {
        cout << processes[process].processName << "     |";
        for (int time = 0; time < maxSeconds; time++)
            cout << *(processesPrintingArray + process * maxSeconds + time) << '|';
        cout << " \n";
    }
}
void Scheduler::printStats()
{
    float sum, mean, sum2;
    cout << "Process    |";
    for (int i = 0; i < numberOfProcesses; i++)
        cout << "  " << processes[i].processName << "  |";
    cout << endl;
    cout << "Arrival    |";
    for (int i = 0; i < numberOfProcesses; i++)
    {
        if (processes[i].arrivalTime < 10)
            cout << "  " << processes[i].arrivalTime << "  |";
        else
            cout << " " << processes[i].arrivalTime << "  |";
    }
    cout << endl;
    cout << "Service    |";
    for (int i = 0; i < numberOfProcesses; i++)
    {
        if (processes[i].arrivalTime < 10)
            cout << "  " << processes[i].serveTime << "  |";
        else
            cout << " " << processes[i].serveTime << "  |";
    }
    cout << " Mean|" << endl;
    cout << "Finish     |";
    for (int i = 0; i < numberOfProcesses; i++)
    {
        if (processes[i].finishTime >= 10)
            cout << " " << processes[i].finishTime << "  |";
        else
            cout << "  " << processes[i].finishTime << "  |";
    }
    cout << "-----|" << endl;
    cout << "Turnaround |";
    for (int i = 0; i < numberOfProcesses; i++)
    {

        if (processes[i].turnAroundTime >= 10)
            cout << " " << (int)processes[i].turnAroundTime << "  |";
        else
            cout << "  " << (int)processes[i].turnAroundTime << "  |";
        sum += processes[i].turnAroundTime;
    }
    cout << fixed;
    cout << setprecision(2);
    mean = (sum * 1.0) / numberOfProcesses;
    if (mean >= 10)
        cout << mean << "|";
    else
        cout << " " << mean << "|";
    cout << endl;
    cout << "NormTurn   |";
    sum2 = 0;
    for (int i = 0; i < numberOfProcesses; i++)
    {
        if (processes[i].NormTurnTime > 10)
            cout << processes[i].NormTurnTime << "|";
        else
            cout << " " << processes[i].NormTurnTime << "|";
        sum2 += (processes[i].NormTurnTime * 1.0);
    }

    mean = (sum2 * 1.0) / numberOfProcesses;
    if (mean > 10)
        cout << mean << "|";
    else
        cout << " " << mean << "|";
    cout << endl;
}
void Scheduler::clearTables()
{

    for (int i = 0; i < numberOfProcesses; i++)
    {
        for (int j = 0; j < maxSeconds; j++)
            *(processesPrintingArray + i * maxSeconds + j) = ' ';
    }
    for (int i = 0; i < numberOfProcesses; i++)
    {
        processes[i].finishTime = 0;
        processes[i].turnAroundTime = 0;
        processes[i].NormTurnTime = 0;
        processes[i].processState = ' ';
        processes[i].remainingTime = processes[i].serveTime;
    }
    processorBusy = false;
    while (!readyQueue.empty())
        readyQueue.pop();
    while (!readyPriorityQueue.empty())
        readyPriorityQueue.pop();
    FBQueues.clear();
}
void Scheduler::splitPolicyAndParameter(string str)
{
    string w = "";
    pair<int, int> policies;
    bool parameterExists = false;
    policies.second = -1;
    for (int i = 0; i < str.length(); i++)
    {
        if (str[i] == '-')
        {
            parameterExists = true;
            policies.first = stoi(w);
            w = "";
        }
        else if (str[i] == ',')
        {
            if (parameterExists)
                policies.second = stoi(w);
            else
            {
                policies.first = stoi(w);
                policies.second = -1;
            }
            w = "";
            schedulongPoliceis.push_back(policies);
            parameterExists = false;
        }
        else
            w = w + str[i];
    }
    if (parameterExists)
        policies.second = stoi(w);
    else
        policies.first = stoi(w);
    schedulongPoliceis.push_back(policies);
}
void Scheduler::splitPrcoessAndTimes(string str, int id)
{
    Process process;
    string w = "";
    process.processName = str[0];
    for (int i = 2; i < str.length(); i++)
    {
        if (str[i] == ',')
        {
            process.arrivalTime = stoi(w);
            w = "";
        }
        else
            w = w + str[i];
    }
    processorBusy = false;
    process.processState = ' ';
    if (schedulongPoliceis[0].first == 8)
    {
        process.priority = stoi(w);
        process.currentPriority = stoi(w);
        process.serveTime = stoi(w);
    }
    else
        process.serveTime = stoi(w);
    process.remainingTime = process.serveTime;
    process.waitingTime = 0;
    process.id = id;
    processes.push_back(process);
}
void Scheduler::readFile()
{
    processorBusy = false;
    string temp1, temp2;
    cin >> type;
    cin >> temp1;
    splitPolicyAndParameter(temp1);
    cin >> maxSeconds;
    cin >> numberOfProcesses;

    for (int i = 0; i < numberOfProcesses; i++)
    {
        cin >> temp2;
        splitPrcoessAndTimes(temp2, i);
    }
    processesPrintingArray = new char[numberOfProcesses * maxSeconds];
    currentProcess.processName = 0;
    currentProcess.q = 0;
    clearTables();
}
void Scheduler::printHeader()
{
    for (int i = 0; i < maxSeconds + 1; i++)
        cout << i % 10 << ' ';
    cout << "\n";
    printDashes();
}
void Scheduler::printDashes()
{
    cout << "------------------------------------------------";
}
int main(void)
{
    Scheduler scheduler;
    scheduler.readFile();
    scheduler.execute();
    return 0;
}