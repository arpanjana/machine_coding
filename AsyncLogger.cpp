#include <iostream>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>

using namespace std;

class AsyncLogger{
    queue<string> q;
    mutex mtx;
    condition_variable cv;
    thread th;
    bool isStop = false;
    public:
    AsyncLogger(){
        th = thread([this](){
            while(true)
            {
                string msg;
                {
                    unique_lock<mutex> lock(mtx);
                    cv.wait(lock,[this]{return !q.empty() || isStop;});
                    if(q.empty() && isStop)
                    {
                        return;
                    }
                    msg = q.front();
                    q.pop();
                }
                cout << msg << endl;
            }
        });
    }

    void log(string msg){
        {
            unique_lock<mutex> lock(mtx);
            q.push(msg);
        }
        cv.notify_one();
    }

    ~AsyncLogger(){
        {
            unique_lock<mutex> lock(mtx);
            isStop = true;
        }
        cv.notify_one();
        // thread-clean up...
        th.join();
    }

};

int main(){
    
    {
        AsyncLogger logger;
        
        // Input sequence fired rapidly from the main thread
        logger.log("Log 1: System started.");
        logger.log("Log 2: Processing data...");
        logger.log("Log 3: Shutting down.");
        
    } // 'logger' is destroyed here.

    return 0;
}