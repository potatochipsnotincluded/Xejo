#include "CommandParser.h"

#include <print>
#include <string>
#include <vector>
#include <functional>
#include <sstream>
#include <algorithm>
#include <cstdio>
#include <regex>

namespace Core::Parser {

    void Bind(const Command& command)
	{
        m_Commands.push_back(command);
    }

    void Parse(std::string inputString)
    {
        static std::regex pattern = std::regex("\\s*\\b(the|a)\\b", std::regex_constants::icase);
        std::string input = std::regex_replace(inputString, pattern, "");

        std::vector<std::string> segments;
        {
            std::istringstream iss = std::istringstream(input);
            std::string word;
            std::string current;
            while (iss >> word)
            {
                if (word == "and")
                {
                    if (!current.empty())
                    {
                        segments.push_back(current);
                        current.clear();
                    }
                }
                else
                {
                    if (!current.empty()) current += ' ';
                    current += word;
                }
            }
            if (!current.empty()) segments.push_back(current);
        }

        if (segments.size() > 1)
        {
            for (auto& seg : segments) Parse(seg);
            return;
        }

        std::vector<std::string> inputWords;
        std::istringstream iss(input);
        for (std::string s; iss >> s;) inputWords.push_back(s);

        for (auto& cmd : m_Commands)
        {
            std::vector<std::string> patternWords;
            std::istringstream pss(cmd.Format);
            for (std::string s; pss >> s;) patternWords.push_back(s);

            size_t j = 0;
            std::vector<std::string> args;
            bool match = true;

            for (size_t i = 0; i < patternWords.size(); ++i)
            {
                if (patternWords[i] == "*")
                {
                    if (i == patternWords.size() - 1)
                    {
                        std::string rest;
                        for (size_t k = j; k < inputWords.size(); ++k)
                        {
                            if (!rest.empty()) rest += ' ';
                            rest += inputWords[k];
                        }
                        args.push_back(rest);
                        j = inputWords.size();
                    }
                    else
                    {
                        if (j >= inputWords.size())
                        {
                            match = false;
                            break;
                        }
                        args.push_back(inputWords[j]);
                        ++j;
                    }
                }
                else
                {
                    if (j >= inputWords.size() || patternWords[i] != inputWords[j])
                    {
                        match = false;
                        break;
                    }
                    ++j;
                }
            }

            if (match && j != inputWords.size()) match = false;
            if (match && args.size() == cmd.ArgumentCount)
            {
                cmd.Callback(args);
                return;
            }
        }

        std::print("I don't understand that command.\n");
    }

}