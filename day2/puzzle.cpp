#include <cstddef>
#include <print>
#include <cstdio>
#include <fstream>
#include <string>
#include <algorithm>

constexpr std::string templateString{"roygbv"};
constexpr std::string sortingString{"rvbgyo"};

static std::string getFileAsString(std::ifstream& file)
{
	std::string fragment{};
	std::string	fileContent{};

	while(std::getline(file, fragment))
	{
		fileContent += fragment;
	}
	return fileContent;
}

static bool calculateAlgorithm(const std::string& fileContent, size_t& result)
{
	size_t positionInTemplate{0u};
	size_t previousPosition{0u};
	size_t sizeTemplate{templateString.size()};

	for (const char& character : fileContent)
	{
		positionInTemplate = templateString.find(character);
		if (positionInTemplate == sizeTemplate)
		{
			return false;
		}
		if (positionInTemplate > previousPosition)
		{
			result += (positionInTemplate - previousPosition);
		}
		else
		{
			result += (6 - (previousPosition - positionInTemplate));
		}
		previousPosition = positionInTemplate;
	}
	return true;
}

static bool calculatePart1(const std::string& fileContent)
{
	size_t	result{0u};

	if (!calculateAlgorithm(fileContent, result))
	{
		return false;
	}
	std::println("The result for part one is {0}", result);
	return true;
}

static std::string sortingFunction(std::string& fileContent)
{
	//Not the most efficient algorithm, but it delivers the result
	std::string result{};

	for (char templateCharacter: sortingString)
	{
		for (char character : fileContent)
		{
			if (character == templateCharacter)
			{
				result.push_back(character);
			}
		}
	}
	return result;
}

static bool calculatePart2(std::string& fileContent)
{
	size_t	result{0u};

	std::string part2Content{sortingFunction(fileContent)};
	if (!calculateAlgorithm(part2Content, result))
	{
		return false;
	}
	std::println("The result for part two is {0}", result);
	return true;
}

int main(int argc, char** argv)
{
	if (argc != 2)
	{
		std::println(stderr, "Invalid amount of arguments");
		return 1;
	}
	std::ifstream file{argv[1]};
	if (file.bad() || file.fail())
	{
		std::println(stderr, "Error trying to open the file");
		return 1;
	}
	std::string fileContent{getFileAsString(file)};
	const bool statusPart1{calculatePart1(fileContent)};
	if (!statusPart1)
	{
		std::println(stderr, "Error calculating part1");
		return 1;
	}
	const bool statusPart2{calculatePart2(fileContent)};
	if (!statusPart2)
	{
		std::println(stderr, "Error calculating part1");
		return 1;
	}
	file.close();
	return 0;
}
