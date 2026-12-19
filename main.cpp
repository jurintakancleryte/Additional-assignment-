#include <bits/stdc++.h>
using namespace std;

string cleanWord(const string &rawWord)
{
    string cleaned;
    for (unsigned char c : rawWord)
    { // avoid undefient behaviour of non-ascii values
        if (isalnum(c))
        {
            cleaned += static_cast<char>(tolower(c));
        }
    }
    return cleaned;
}

int main()
{
    ifstream inputFile("file1.txt");
    if (!inputFile.is_open())
    {
        cout << "Error, file could not be opened" << endl;
        return 0;
    }

    map<string, int> wordCount;
    map<string, set<int>> crossReference; // in set we cannot have dublicate values
    string line;
    int lineNumber = 0;
    set<string> URLS;

    regex urlPattern(R"(((https?:\/\/)?(www\.)?[a-zA-Z0-9-]+\.[a-zA-Z]{2,}(\/[a-zA-Z0-9_./-]*)?))");  //regex - regular expression

    while (getline(inputFile, line))
    {
        string rawWord;
        lineNumber++;
        istringstream lineStream(line); // we read the complete line not word by word

        auto matchesBegin = sregex_iterator(line.begin(), line.end(), urlPattern);
        auto matchesEnd = sregex_iterator();

        for (std::sregex_iterator it = matchesBegin; it != matchesEnd; ++it) {
            std::string url = it->str();

            // Remove trailing punctuation if URL was at the end of a sentence
            while (!url.empty() && (url.back() == '.' || url.back() == ',' || url.back() == ')')) {
                url.pop_back();
            }

            URLS.insert(url);
        }

        while (lineStream >> rawWord)
        {
            string word = cleanWord(rawWord);
            if (!word.empty())
            {
                wordCount[word]++;
                crossReference[word].insert(lineNumber);  //for specific word we insert the line number it is found in
            }
        }
    }
    inputFile.close();

    ofstream outputFile("task.txt");
    outputFile << left << setw(50) << "Word" << setw(30) << "Count" << "Line Number\n"; 
    outputFile << string(100, '-') << "\n";

    for (auto it : wordCount)
    {
        string w = it.first;
        int count = it.second;
        if (count > 1)
        {
            outputFile << left << setw(50) << w << setw(30) << count;
            for(int lineNum: crossReference[w]){
                outputFile << lineNum << " ";
            }
            outputFile << "\n";
        }
    }
    outputFile.close();

     // print extracted URLs to the console
    std::cout << "=== Extracted URLs ===\n";
    if (URLS.empty()) {
        std::cout << "No URLs found.\n";
    } else {
        for (const std::string& url : URLS) {
            std::cout << url << "\n";
        }
    }

    return 0;
}