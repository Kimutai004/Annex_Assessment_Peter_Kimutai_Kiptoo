#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <curl/curl.h>
#include <json/json.h>

using namespace std;

// Callback function to handle response data
size_t WriteCallback(void *contents, size_t size, size_t nmemb, string *s) {
    s->append((char*)contents, size * nmemb);
    return size * nmemb;
}

// Structure to hold article data
struct Article {
    string name;
    int comments;
    
    // Comparator for sorting
    // Primary: decreasing by num_comments
    // Secondary: alphabetically decreasing by article name
    bool operator<(const Article &other) const {
        if (comments != other.comments) {
            return comments > other.comments;  // Descending by comments
        }
        return name > other.name;  // Descending by name (reverse alphabetical)
    }
};

// Function to fetch JSON from API
string fetchFromAPI(const string &url) {
    CURL *curl = curl_easy_init();
    string readBuffer;
    
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        
        CURLcode res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            cerr << "Error: " << curl_easy_strerror(res) << endl;
        }
        
        curl_easy_cleanup(curl);
    }
    
    return readBuffer;
}

vector<string> topArticles(int limit) {
    vector<Article> allArticles;
    int currentPage = 1;
    int totalPages = 1;
    
    // Fetch all pages
    while (currentPage <= totalPages) {
        string url = "https://jsonmock.hackerrank.com/api/articles?page=" + to_string(currentPage);
        string response = fetchFromAPI(url);
        
        // Parse JSON
        Json::Value root;
        Json::CharReaderBuilder builder;
        string errs;
        istringstream s(response);
        
        if (!Json::parseFromStream(builder, s, &root, &errs)) {
            cerr << "JSON Parse Error: " << errs << endl;
            break;
        }
        
        // Get total pages (only on first iteration)
        if (currentPage == 1) {
            totalPages = root["total_pages"].asInt();
        }
        
        // Process articles from this page
        Json::Value data = root["data"];
        for (unsigned int i = 0; i < data.size(); i++) {
            string articleName;
            int numComments = 0;
            
            // Determine article name
            if (!data[i]["title"].isNull() && !data[i]["title"].asString().empty()) {
                articleName = data[i]["title"].asString();
            } else if (!data[i]["story_title"].isNull() && !data[i]["story_title"].asString().empty()) {
                articleName = data[i]["story_title"].asString();
            } else {
                // Skip this article if both are null/empty
                continue;
            }
            
            // Get number of comments (treat null as 0)
            if (!data[i]["num_comments"].isNull()) {
                numComments = data[i]["num_comments"].asInt();
            }
            
            allArticles.push_back({articleName, numComments});
        }
        
        currentPage++;
    }
    
    // Sort articles
    sort(allArticles.begin(), allArticles.end());
    
    // Collect top 'limit' article names
    vector<string> result;
    for (int i = 0; i < limit && i < (int)allArticles.size(); i++) {
        result.push_back(allArticles[i].name);
    }
    
    return result;
}

// Test function
int main() {
    cout << "Fetching top articles..." << endl;
    
    vector<string> articles = topArticles(2);
    
    cout << "\nTop 2 Articles:" << endl;
    for (const string &article : articles) {
        cout << article << endl;
    }
    
    return 0;
}
