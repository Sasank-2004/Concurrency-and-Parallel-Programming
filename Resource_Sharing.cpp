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
#include <semaphore.h>
#include <cstdlib>
using namespace std;
using namespace std::chrono;
sem_t sample,*mutex;
int P,C,K,m1,m2;
string *ent,*ext,*ride_req,*ride_ent,*ride_ext;
int *val,*car,*passenger_time,*car_time;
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
    ent[n] = find_time();
    int i,j,t1,t2;
    auto start = high_resolution_clock::now();
    for(i=0;i<K;i++)
    {
        ride_req[n*K+i] = find_time();
        sem_wait(&sample);
        j = rand() % C;
        while(car[j] == 1) j = (j+1) % C;
        sem_wait(&mutex[j]);
        ride_ent[n*K+i] = find_time();
        car[j] = 1;
        val[n*K+i] = j;
        auto start1 = high_resolution_clock::now();      
        t1 = exponential(m1);
        this_thread::sleep_for(milliseconds(t1));
        car[j] = 0;
        auto stop1 = high_resolution_clock::now();
        auto duration1 = duration_cast<microseconds>(stop1 - start1);
        car_time[j] += duration1.count();
        sem_post(&mutex[j]);
        sem_post(&sample);
        ride_ext[n*K+i] = find_time();
        t2 = exponential(m2);
        this_thread::sleep_for(milliseconds(t2));
    } 
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);
    passenger_time[n] = duration.count();
    ext[n] = find_time();
}
void Print(string file)
{
    ofstream fp;
    fp.open(file);
    int i,j;
    string str;
    for(i=0;i<P;i++)
    {
        fp << "Passenger " << i+1 << " enters museum at " << ent[i] << endl;
        for(j=0;j<K;j++)
        {
            fp << "Passenger " << i+1 << " makes request number " << j+1 << " at " << ride_req[i*K+j] << endl;
            fp << "Car " << val[i*K+j] + 1 << " accepts passenger " << i+1 << " ride number " << j+1 << " at " << ride_ent[i*K+j] << endl;
            fp << "Passenger " << i+1 << " finishes ride number " << j+1 << " at " << ride_ext[i*K+j] << endl;
        }
        fp << "Passenger " << i+1 << " exits from museum at " << ext[i] << endl;
    }
    fp.close();
}
int main()
{
    srand(time(0));
    ifstream fp;
    int i,j;
    fp.open("inp-params.txt");
    fp >> P;
    fp >> C;
    fp >> m1;
    fp >> m2;
    fp >> K;
    fp.close();
    mutex = new sem_t[C];
    ent = new string[P];
    ext = new string[P];
    ride_req = new string[P*K];
    ride_ent = new string[P*K];
    ride_ext = new string[P*K];
    val = new int[P*K];
    car = new int[C];
    passenger_time = new int[P];
    car_time = new int[C];
    sem_init(&sample,0,C);
    for(i=0;i<C;i++) sem_init(&mutex[i],0,1);
    for(i=0;i<C;i++) car_time[i] = 0;
    thread t[P];
    for(i=0;i<P;i++) t[i] = thread(hello,i);
    for(i=0;i<P;i++) t[i].join();
    Print("output.txt");
    sem_destroy(&sample);
    for(i=0;i<C;i++) sem_destroy(&mutex[i]);
    delete[] mutex,ent,ext,val,car,passenger_time,car_time,ride_ent,ride_ext,ride_req;
    return 0;
}