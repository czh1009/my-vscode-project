#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cctype>
#include <sstream>

bool isDelimiter(char c) // 判断字符是否为分隔符
{
    return std::isspace(c) || c == '!' || c == ',' || c == '.' ||
           c == '?' || c == ';' || c == ':';
}
bool isEmptyLine(const std::string &line)
{
    for (char c : line)
    {
        if (!std::isspace(c))
        {
            return false;
        }
    }
    return true;
}
std::string cleanWord(const std::string &word)
{
    std::string result;
    for (char c : word)
    {
        if (!isDelimiter(c))
        {
            result += std::tolower(c);
        }
    }
    return result;
}
void analyzeFile(const std::string &filename, const std::string &outputFile)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "错误：无法打开文件 " << filename << std::endl; // 统计文件内容
        return;
    }

    int lineCount = 0;
    int wordCount = 0;
    std::map<std::string, int> wordFreq;
    std::string line;
    while (std::getline(file, line))
    {
        if (!isEmptyLine(line))
        {
            lineCount++;
        }
        std::stringstream ss(line);
        std::string word;
        while (ss >> word)
        {
            std::string clean = cleanWord(word);
            if (!clean.empty())
            {
                wordCount++;
                wordFreq[clean]++;
            }
        }
    }
    file.close();
    std::vector<std::pair<std::string, int>> wordVec(wordFreq.begin(), wordFreq.end());
    std::sort(wordVec.begin(), wordVec.end(),
              [](const std::pair<std::string, int> &a, const std::pair<std::string, int> &b)
              {
                  return a.second > b.second;
              }); // 将map转为vector进行排序
    std::ofstream outFile(outputFile);
    if (!outFile.is_open())
    {
        std::cerr << "错误：无法创建输出文件 " << outputFile << std::endl;
        return;
    }
    outFile << "总行数：" << lineCount << std::endl;
    outFile << "总单词数：" << wordCount << std::endl;
    outFile << "高频单词Top5：" << std::endl;
    int count = 0;
    for (const auto &pair : wordVec)
    {
        if (pair.second >= 2 && count < 5)
        {
            outFile << pair.first << " " << pair.second << "次" << std::endl;
            count++;
        }
    }
    while (count < 5) // 如果高频词不足5个，输出剩余的信息
    {
        if (count < wordVec.size())
        {
            outFile << wordVec[count].first << " " << wordVec[count].second << "次" << std::endl;
        }
        else
        {
            outFile << "- 0次" << std::endl;
        }
        count++;
    }
    outFile.close();
    std::cout << "分析完成！结果已保存到 " << outputFile << std::endl;
}



int main(int argc, char *argv[])
{
    std::string inputFile = "test.txt";
    std::string outputFile = "result.txt";
    if (argc >= 2)
    {
        inputFile = argv[1];
    }
    for (int i = 2; i < argc; i++)
    {
        std::string arg = argv[i];
        if (arg == "--output" && i + 1 < argc)
        {
            outputFile = argv[i + 1];
            i++;
        } 
    }
    analyzeFile(inputFile, outputFile);
    return 0;
}