// Laboratorna robota 3
#include <cassert>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <utility>
#include <vector>

// Obrizannya zvychainykh ASCII-probiliv z obokh kraiv ryadka.
std::string trimSpaces(const std::string& text)
{
    std::size_t start{ text.find_first_not_of(' ') };
    if (start == std::string::npos)
    {
        return "";
    }
    std::size_t end{ text.find_last_not_of(' ') };
    return text.substr(start, end - start + 1);
}

// Dodavannya zapysu lyshe pislya perevirky danykh (1..60 baitiv UTF-8, 0..25 sklyanok).
bool addDrinkRecord(
    std::vector<std::string>& names,
    std::vector<int>& glasses,
    const std::string& rawName,
    int count)
{
    const std::string name{ trimSpaces(rawName) };
    if (name.empty() || name.size() > 60
        || count < 0 || count > 25
        || names.size() >= 30)
    {
        return false;
    }

    names.push_back(name);
    glasses.push_back(count);
    return true;
}

void printRecords(
    const std::vector<std::string>& names,
    const std::vector<int>& glasses)
{
    if (names.empty())
    {
        std::cout << "Kolektsiya porozhnya.\n";
        return;
    }

    for (std::size_t i{ 0 }; i < names.size(); ++i)
    {
        std::cout << i + 1 << ". " << names[i]
            << ": " << glasses[i] << " skl.\n";
    }
}

void searchRecords(
    const std::vector<std::string>& names,
    const std::vector<int>& glasses,
    const std::string& rawQuery)
{
    const std::string query{ trimSpaces(rawQuery) };
    if (query.empty())
    {
        std::cout << "Poshukovyi zapyt ne mozhe buty porozhnim.\n";
        return;
    }

    bool found{ false };
    for (std::size_t i{ 0 }; i < names.size(); ++i)
    {
        if (names[i].find(query) != std::string::npos)
        {
            std::cout << names[i]
                << ": " << glasses[i] << " skl.\n";
            found = true;
        }
    }

    if (!found)
    {
        std::cout << "Zbihiv nemae.\n";
    }
}

void filterRecords(
    const std::vector<std::string>& names,
    const std::vector<int>& glasses,
    int threshold)
{
    if (threshold < 0 || threshold > 25)
    {
        std::cout << "Porih mae buty v mezhakh [0; 25].\n";
        return;
    }

    bool found{ false };
    for (std::size_t i{ 0 }; i < names.size(); ++i)
    {
        if (glasses[i] <= threshold)
        {
            std::cout << names[i]
                << ": " << glasses[i] << " skl.\n";
            found = true;
        }
    }

    if (!found)
    {
        std::cout << "Nemae zapysiv, shcho vidpovidaiut umovi.\n";
    }
}

void printStatistics(
    const std::vector<std::string>& names,
    const std::vector<int>& glasses)
{
    if (glasses.empty())
    {
        std::cout << "Kilkist: 0\n";
        std::cout << "Suma sklyanok: 0\n";
        std::cout << "Serednye / min / max: nemae zapysiv dlya statystyky.\n";
        return;
    }

    long long sum{ 0 };
    std::size_t minIndex{ 0 };
    std::size_t maxIndex{ 0 };

    for (std::size_t i{ 0 }; i < glasses.size(); ++i)
    {
        sum += glasses[i];
        if (glasses[i] < glasses[minIndex])
        {
            minIndex = i;
        }
        if (glasses[i] > glasses[maxIndex])
        {
            maxIndex = i;
        }
    }

    const double average{
        static_cast<double>(sum) / glasses.size()
    };

    std::cout << "Kilkist: " << glasses.size() << '\n';
    std::cout << "Suma sklyanok: " << sum << '\n';
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Serednye znachennya: " << average << '\n';
    std::cout << "Minimum: " << glasses[minIndex]
        << " (" << names[minIndex] << ")\n";
    std::cout << "Maksymum: " << glasses[maxIndex]
        << " (" << names[maxIndex] << ")\n";
}

// Sortuvannya vyborom za spadannyam; perestavlyaemo obydva polya zapysu.
void sortRecords(
    std::vector<std::string>& names,
    std::vector<int>& glasses)
{
    for (std::size_t i{ 0 }; i < glasses.size(); ++i)
    {
        std::size_t maxIndex{ i };
        for (std::size_t j{ i + 1 }; j < glasses.size(); ++j)
        {
            if (glasses[j] > glasses[maxIndex])
            {
                maxIndex = j;
            }
        }
        std::swap(glasses[i], glasses[maxIndex]);
        std::swap(names[i], names[maxIndex]);
    }
}

// Chytannya tsiloho chysla u mezhakh [minVal; maxVal].
bool readIntInRange(const std::string& prompt, int minVal, int maxVal, int& out)
{
    while (true)
    {
        std::cout << prompt;
        if (!(std::cin >> out))
        {
            return false; // pomylka formatu abo EOF
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (out >= minVal && out <= maxVal)
        {
            return true;
        }
        std::cout << "Pomylka: znachennya mae buty v mezhakh ["
            << minVal << "; " << maxVal << "]. Povtorit.\n";
    }
}

// Chytannya validnoi nazvy abo zapytu (1..60 baitiv UTF-8 pislya trim).
bool readValidText(const std::string& prompt, std::string& out)
{
    while (true)
    {
        std::cout << prompt;
        std::string raw{};
        if (!std::getline(std::cin, raw))
        {
            return false; // EOF
        }
        const std::string trimmed{ trimSpaces(raw) };
        if (!trimmed.empty() && trimmed.size() <= 60)
        {
            out = trimmed;
            return true;
        }
        std::cout << "Pomylka: pislya trim tekst mae buty vid 1 do 60 baitiv (UTF-8).\n";
    }
}

int main()
{
    assert(trimSpaces("  Ranok  ") == "Ranok");
    assert(trimSpaces("   ").empty());

    std::vector<std::string> names{};
    std::vector<int> glasses{};

    int n{ 0 };
    if (!readIntInRange("Vvedit kilkist zapysiv (0-20): ", 0, 20, n))
    {
        std::cerr << "Pomylka vvedennya abo EOF. Robotu perervano.\n";
        return 1;
    }

    for (int i{ 0 }; i < n; ++i)
    {
        std::cout << "\nZapys #" << (i + 1) << ":\n";
        std::string name{};
        int count{ 0 };

        if (!readValidText("  Nazva (1-60 baitiv): ", name))
        {
            std::cerr << "Pomylka vvedennya abo EOF. Zapys ne dodano.\n";
            return 1;
        }
        if (!readIntInRange("  Kilkist sklyanok (0-25): ", 0, 25, count))
        {
            std::cerr << "Pomylka vvedennya abo EOF. Nepovnyi zapys ne dodano.\n";
            return 1;
        }
        if (!addDrinkRecord(names, glasses, name, count))
        {
            std::cerr << "Dosyahnuto limit kolektsii abo nekorektni dani.\n";
            return 1;
        }
    }

    assert(names.size() == glasses.size());

    std::cout << "\n=== Usi zapysy ===\n";
    printRecords(names, glasses);

    std::string query{};
    if (!readValidText("\nVvedit poshukovyi zapyt (rehistrozalezhnyi): ", query))
    {
        std::cerr << "Pomylka vvedennya abo EOF. Poshuk perervano.\n";
        return 1;
    }

    std::cout << "\n=== Poshuk: '" << query << "' ===\n";
    searchRecords(names, glasses, query);

    std::cout << "\n=== Kilkist <= 12 ===\n";
    filterRecords(names, glasses, 12);

    std::cout << "\n=== Statystyka ===\n";
    printStatistics(names, glasses);

    std::vector<std::string> sortedNames{ names };
    std::vector<int> sortedGlasses{ glasses };
    sortRecords(sortedNames, sortedGlasses);

    std::cout << "\n=== Vidsortovana kopiya (za spadannyam) ===\n";
    printRecords(sortedNames, sortedGlasses);
    return 0;
}
