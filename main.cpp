#include <iostream>
#include <vector>
#include <sstream>
#include <chrono>
#include <thread>
#include <queue>
#include <functional>
#include <mutex>
#include <condition_variable>
#include <fstream>
#include <atomic>

std::string file_path{""};
std::string search_keywords{""};
std::string delimiter{","};
std::vector<std::string> keywords{""};
uint num_of_keywords{0};
std::atomic<bool> search_ongoing{false};

std::queue<std::function<void()>> jobs;
std::mutex m;
std::condition_variable cv;
std::vector<std::thread> workers;
bool stop = false;


void display_done_message() {
    std::cout << "\rSearch complete!            " << std::endl;
}

void worker() {
    while (true) {
        std::function<void()> job;

        {
            std::unique_lock<std::mutex> lock(m);
            cv.wait(lock, [] { return stop || !jobs.empty(); });

            if (stop && jobs.empty()) {
                search_ongoing.store(false);
                return;
            }

            job = jobs.front();
            jobs.pop();
        }

        job();
    }
}

void start(int numThreads) {
    for (int i = 0; i < numThreads; i++) {
        workers.emplace_back(worker);
    }
}

void shutdown() {
    {
        std::lock_guard<std::mutex> lock(m);
        stop = true;
    }
    cv.notify_all();

    for (auto& t : workers) {
        t.join();
    }
}

void submit(std::function<void()> job) {
    {
        std::lock_guard<std::mutex> lock(m);
        jobs.push(job);
    }
    cv.notify_one();
}

std::vector<std::string> split_keywords(std::string& search_keywords) {
    std::vector<std::string> keywords;
    std::stringstream ss(search_keywords);
    std::string keyword;

    while (std::getline(ss, keyword, ',')) {
        keywords.push_back(keyword);
    }

    return keywords;
}

bool input_checker(std::string& file_path, std::string& search_keywords) {
    //check if file path is valid
    if (FILE *file = fopen(file_path.c_str(), "r")) {
        fclose(file);
    } else {
        std::cout << "Invalid file path. Please check and try again." << std::endl;
        return false;
    }

    //store keywords to search
    keywords = split_keywords(search_keywords);
    if (keywords.empty()) {
        std::cout << "No keywords entered. Please check and try again." << std::endl;
        return false;
    }

    auto comma_pos = search_keywords.find(delimiter);
    if (comma_pos == std::string::npos) {
        std::cout << "Single keyword search: " << search_keywords << std::endl;
    }

    num_of_keywords = keywords.size();

    //debug
    std::cout << "DEBUG Number of keywords: " << num_of_keywords << std::endl;
    for (auto &keyword : keywords) {
        std::cout << "DEBUG Keyword: " << keyword << std::endl;
    }

    return true;
}

void display_searching_text() {

    while (search_ongoing) {
        std::cout << "\rSearching." << std::flush;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "\rSearching.." << std::flush;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "\rSearching..." << std::flush;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "\r               \r" << std::flush;
    }
    
    display_done_message();

}

void search_in_file(const std::string& keyword) {
    std::ifstream file(file_path);
    std::string line;
    uint word_len = static_cast<uint>(keyword.length());
    uint count{0};

    if (file.is_open()) {
        while (std::getline(file, line)) {
            int pos = line.find(keyword);
            while (pos != std::string::npos) {
                // Keyword found in the line
                count++;
                pos = line.find(keyword, pos + word_len);
            }
        }
    }

    //debug
    std::unique_lock<std::mutex> lock(m);
    std::cout << "DEBUG Keyword: " << keyword << " Count: " << count << std::endl;
    
    // search_ongoing.store(false);
    // display_done_message();

}

int main() {
    std::cout << "Welcome to the file parser project!" << std::endl;
    std::cout << "Enter the file to parse (complete file path): ";
    std::cin >> file_path;

    std::cout << "Enter the keywords to search for (separated by commas): ";
    std::cin >> search_keywords;

    bool is_valid = input_checker(file_path, search_keywords);

    if (!is_valid) {
        return 1;
    }

    search_ongoing = true;

    start(num_of_keywords);
    for (auto &keyword : keywords) {
        submit([keyword] { search_in_file(keyword); });
    }
    shutdown();

    std::this_thread::sleep_for(std::chrono::seconds(2));

    //std::thread t2(search_in_file, keywords[0]);

    std::thread t(display_searching_text);
    
    //start(num_of_keywords);
    //submit(sear)
    
    if (t.joinable()) {
        t.join();
    }
    // if (t2.joinable()) {
    //     t2.join();
    // }

    return 0;
}