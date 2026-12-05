#include <cstdint>
#include <cstdio>
#include <unordered_map>
#include <string>
#include <fstream>
#include <print>
#include <vector>
#include <algorithm>
#include <utility>

static void populateMap(std::unordered_map<std::string, uint32_t>& data, std::ifstream& file)
{
	std::string temp;
	while (std::getline(file,temp))
	{
		if (data.contains(temp))
		{
			data[temp] += 1;
		}
		else
		{
			data[temp] = 1;
		}
		temp.clear();
	}
}

static void findMaximun(const std::unordered_map<std::string, uint32_t>& data, std::vector<std::string>& occurrences, std::vector<std::string>& omisions)
{
	uint32_t referenceValue{0};
	std::string referenceKey{""};

	for (auto& [key, value] : data)
	{
		if (std::ranges::find(omisions, key) != omisions.end())
		{
			continue;
		}
		if (value >= referenceValue)
		{
			referenceValue = value;
			referenceKey = key;
		}
	}
	if (referenceKey != "")
	{
		occurrences.push_back(referenceKey);
		omisions.emplace_back(std::move(referenceKey));
	}
}

static void findMinimun(const std::unordered_map<std::string, uint32_t>& data, std::vector<std::string>& occurrences, std::vector<std::string>& omisions)
{
	uint32_t referenceValue{UINT32_MAX};
	std::string referenceKey{""};

	for (auto& [key, value] : data)
	{
		if (std::ranges::find(omisions, key) != omisions.end())
		{
			continue;
		}
		if (value <= referenceValue)
		{
			referenceValue = value;
			referenceKey = key;
		}
	}
	if (referenceKey != "")
	{
		occurrences.push_back(referenceKey);
		omisions.emplace_back(std::move(referenceKey));
	}
}

static void calculateAndPrintResultParts(const std::vector<std::string>& mostOccurrences, const std::vector<std::string>& leastOccurrences)
{
	uint32_t resultMost{1u};
	uint32_t resultLeast{1u};

	try
	{
 		for (const std::string& key : mostOccurrences)
  		{
    		resultMost *= std::stoul(key);
   		}
     	std::println("The result expected in part one is: {0}", resultMost);
      	for (const std::string& key : leastOccurrences)
       	{
       		resultLeast *= std::stoul(key);
        }
        std::println("The result expected in part two is: {0}", resultLeast);
	}
	catch (...)
	{
		std::println(stderr, "Some of the input processed is invalid");
	}
}

std::tuple<std::vector<std::string>, std::vector<std::string>> findOccurrences(const std::unordered_map<std::string, uint32_t>& data)
{
	std::vector<std::string> maxOccurrences{};
	std::vector<std::string> minOccurrences{};
	std::vector<std::string> omisions{};

	findMaximun(data, maxOccurrences, omisions);
	findMaximun(data, maxOccurrences, omisions);
	findMaximun(data, maxOccurrences, omisions);
	omisions.clear();
	findMinimun(data, minOccurrences, omisions);
	findMinimun(data, minOccurrences, omisions);
	findMinimun(data, minOccurrences, omisions);
	return std::make_tuple(maxOccurrences, minOccurrences);
}

int main(int argc, char** argv)
{
	if (argc != 2)
	{
		std::println(stderr, "Invalid amount of arguments");
		return 1;
	}
	std::unordered_map<std::string, uint32_t> data;
	std::ifstream	file(argv[1]);
	if (file.fail() || !file.is_open())
	{
		std::println(stderr, "Error processing the file");
		return 1;
	}
	populateMap(data, file);
	const auto [mostOccurrences, leastOccurrences] = findOccurrences(data);
	calculateAndPrintResultParts(mostOccurrences, leastOccurrences);

	file.close();
	return 0;
}