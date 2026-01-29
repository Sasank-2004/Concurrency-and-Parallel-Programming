#include <iostream>
#include <thread>
#include <ctime>
#include <string>
#include <unistd.h>
#include <atomic>
#include <chrono>
#include <random>
#include <sys/time.h>
#include <fstream>
using namespace std;
using namespace std::chrono;
atomic<bool> lock;
bool expected,new_value;
bool *waiting;
int N,K,m1,m2,count=0,key;
string *req,*ent,*ext;
int *wait;
int exponential(int m)
{
    int seed = chrono::system_clock::now().time_since_epoch().count();
    default_random_engine generator (seed);
    double mean = m;
    exponential_distribution<double> distribution (1/mean);
    double number = distribution(generator);
    return (int)number;
}
string find_time()
{
    time_t tim = time(0);
    tm *now = localtime(&tim);
    struct timeval start_time;
    gettimeofday(&start_time,NULL);    
    string min = to_string(now->tm_min);
    string sec = to_string(now->tm_sec);
    string msec = to_string(start_time.tv_usec / 1000);
    if(now->tm_sec < 10) sec = "0" + sec;
    if(now->tm_min < 10) min = "0" + min;
    if((start_time.tv_usec/ 1000) < 10) msec = "00" + msec;
    else if ( (start_time.tv_usec/ 1000) < 100) msec = "0" + msec;
    string s = to_string(now->tm_min) + ":" + sec + ":" + msec;
    return s;
}
void hello(int n)
{
    // bool expected,new_value;
    int i,t1,t2,j;
    for(i=0;i<K;i++)
    {
        req[n*K+i] = find_time();
        auto start = high_resolution_clock::now();
        waiting[n] = true;
        key = 1;
        while (waiting[n] && key == 1)
        key = lock.compare_exchange_strong(expected,new_value);
        // expected = false;
        waiting[n] = false; 
        ent[n*K+i] = find_time();
        auto stop = high_resolution_clock::now();
        t1 = exponential(m1);
        this_thread::sleep_for(chrono::milliseconds(t1));
        count++;
        j = (n + 1) % N;
        while ((j != n) && !waiting[j])
        j = (j + 1) % N;
        if (j == n) lock.store(false);
        else  waiting[j] = false;
        ext[n*K+i] = find_time();
        t2 = exponential(m2);
        this_thread::sleep_for(chrono::milliseconds(t2));
        auto duration = duration_cast<microseconds>(stop - start);
        wait[n*K+i] =  duration.count();
    }
}
void Print(string file)
{
    ofstream fp;
    fp.open(file);
    int i,j;
    string str;
    for(i=0;i<N;i++)
    {
        for(j=0;j<K;j++)
        {
            if(j==0) str  = "st";
            else if(j==1) str = "nd";
            else if(j==2) str = "rd";
            else str = "th";
            fp<<j+1<< str << " CS requseted at " << req[i*K+j]<< " by thread " << i+1 << endl;
            fp<<j+1<< str << " CS entered at "   << ent[i*K+j]<< " by thread " << i+1 << endl;
            fp<<j+1<< str << " CS exited at "    << ext[i*K+j]<< " by thread " << i+1 << endl;
        }
    }
}
int main()
{
    ifstream fp2;
    int i,j;
    double sum=0;
    fp2.open("inp-params.txt");
    fp2 >> N;
    fp2 >> K;
    fp2 >> m1;
    fp2 >> m2;
    fp2.close();
    lock.store(false);
    expected = false;
    new_value = true;
    waiting = new bool[N];
    for(i=0;i<N;i++) waiting[i] = false;
    req = new string[N*K];
    ent = new string[N*K];
    ext = new string[N*K];
    wait = new int[N*K];
    thread t[N];
    for(i=0;i<N;i++) t[i] = thread(hello,i);
    for(i=0;i<N;i++) t[i].join();
    // Print("output_bounded_waiting_cas.txt");
    for(i=0;i<N;i++)
    {
        for(j=0;j<K;j++) sum = sum + wait[i*K+j];
    }
    delete[] req;
    delete[] ent;
    delete[] ext;
    sum = sum /1000000;
    sum = sum/(N*K);
    cout << sum << " " ;
    return 0;
}