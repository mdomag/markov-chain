#include <iostream>
#include <fstream>
#include <string>
#include <queue>
#include <map>
#include <sstream>
#include <iterator>
#include <vector>
#include <cctype>
#include <ctime>
#include <algorithm>

using namespace std;

// czyszczenie pliku wejściowego
string sanitize(string inputFile)
{
    string sanitized = "";
    ifstream input(inputFile);
    if (input.is_open())
    {
        char ch;
        bool space = false;
        while (input.get(ch))
        {
            if (isalpha(ch))
            {
                sanitized += tolower(ch);
                space = false;
            }
            else if (ch == ' ' || ch == '\n')
            {
                if (!space)
                {
                    sanitized += ' ';
                }
                space = true;
            }
        }
        input.close();
    }
    // cout << sanitized;
    return sanitized;
}

int main()
{
    srand(time(NULL));
    char sep = ' ';

    int k = 4;
    string mode = "words"; //"words"
    int outputLength = 400;

    string inputFile = "input.txt";
    string outputFile = "output.txt";

    string input = sanitize(inputFile);
    vector<string> tokens;

    if (mode == "letters")
    {
        for (char ch : input)
        {
            tokens.push_back(string(1, ch));
        }
    }
    else if (mode == "words")
    {
        stringstream ss(input);
        string word;
        while (ss >> word)
        {
            tokens.push_back(word);
        }
    }

    // k state - next word
    map<vector<string>, vector<string>> model;
    for (int i = 0; i < tokens.size() - k; i++)
    {
        vector<string> state;
        for (int j = i; j < i + k; j++)
        {
            state.push_back(tokens[j]);
        }
        model[state].push_back(tokens[i + k]);
    }

    vector<string> state;
    int start = rand() % (tokens.size() - k + 1);
    for (int i = 0; i < k; i++)
    {
        state.push_back(tokens[start + i]);
    }

    vector<string> result = state;

    for (int i = 0; i < outputLength - k; i++)
    {
        if (model.find(state) != model.end() && !model[state].empty())
        {
            vector<string> options = model[state];
            int rnd = rand() % options.size();
            string next = options[rnd];
            result.push_back(next);
            state.erase(state.begin());
            state.push_back(next);
        }
    }

    ofstream output(outputFile);
    if (output.is_open())
    {
        if (mode == "words")
        {
            ostream_iterator<string> out_it(output, " ");
            copy(result.begin(), result.end(), out_it);
        }
        else
        {
            ostream_iterator<string> out_it(output, "");
            copy(result.begin(), result.end(), out_it);
        }
        output.close();
    }

    return 0;
}
