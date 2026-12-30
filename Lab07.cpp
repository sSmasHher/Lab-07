/******************************
 * Автор:   Полудинцев Никита *
 * Задание: Структуры и файлы *
 * Вариант: 23                *
 *****************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cmath>

using namespace std;

struct Tour {
  string country;
  int stars;
  int restDays;
  double price;
};

bool parseTour(string line, Tour& tour) {
  const int maxStars = 5;
  string starsText, daysText, priceText;
  istringstream lineInput(line);

  for (size_t charIndex = 0; charIndex < line.size(); ++charIndex) {
    if (line[charIndex] < ' ' || line[charIndex] > '~') {
      return false;
    }
  }

  if (!getline(lineInput, tour.country, ';') || tour.country.empty()
    || tour.country.find_first_not_of(' ') == string::npos
    || !getline(lineInput, starsText, ';') || !getline(lineInput, daysText, ';')
    || !getline(lineInput, priceText)) {
    return false;
  }

  istringstream starsInput(starsText);
  istringstream daysInput(daysText);
  istringstream priceInput(priceText);
  if (!(starsInput >> tour.stars) || !starsInput.eof()
    || !(daysInput >> tour.restDays) || !daysInput.eof()
    || !(priceInput >> tour.price) || !priceInput.eof()) {
    return false;
  }

  return tour.stars >= 0 && tour.stars <= maxStars && tour.restDays > 0
    && isfinite(tour.price) && tour.price >= 0.0;
}

bool readTours(string fileName, vector<Tour>& tours, string& error) {
  const size_t maxRecords = 100;
  ifstream input(fileName);
  string line;
  Tour tour;
  size_t lineNumber = 0;

  if (!input.is_open()) {
    error = "ERROR: input file not found";
    return false;
  }

  while (getline(input, line)) {
    ++lineNumber;
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (lineNumber > maxRecords || !parseTour(line, tour)) {
      error = "ERROR line " + to_string(lineNumber);
      return false;
    }
    tours.push_back(tour);
  }

  if (input.bad() || !input.eof()) {
    error = "ERROR read";
    return false;
  }

  return true;
}

void writeTour(ostream& report, const Tour& tour) {
  report << tour.country << "; " << tour.stars << "; "
    << tour.restDays << " days; " << tour.price << "\n";
}

string buildReport(const vector<Tour>& tours, string country) {
  ostringstream report;
  int matchCount = 0;
  size_t longestIndex = 0;
  double totalPrice = 0.0;
  double averagePrice;

  report << fixed << setprecision(2) << "Tours for " << country << ":\n";
  for (size_t tourIndex = 0; tourIndex < tours.size(); ++tourIndex) {
    if (tours[tourIndex].country == country) {
      writeTour(report, tours[tourIndex]);
      totalPrice += tours[tourIndex].price;
      ++matchCount;
    }
    if (tours[tourIndex].restDays > tours[longestIndex].restDays) {
      longestIndex = tourIndex;
    }
  }

  if (matchCount == 0) {
    report << "EMPTY\nAverage price: NONE\n";
  } else {
    averagePrice = totalPrice / matchCount;
    report << "Average price: " << averagePrice << "\n";
  }

  report << "Longest tour:\n";
  if (tours.empty()) {
    report << "NONE\n";
  } else {
    writeTour(report, tours[longestIndex]);
  }

  return report.str();
}

bool writeReport(string fileName, string report) {
  ofstream output(fileName);
  if (!output.is_open()) {
    return false;
  }

  output << report;
  output.close();
  if (!output) {
    return false;
  }

  return true;
}

int main() {
  string inputName, outputName, country, error, report;
  vector<Tour> tours;

  cout << "Input file: ";
  getline(cin, inputName);
  cout << "Output file: ";
  getline(cin, outputName);
  cout << "Country: ";
  getline(cin, country);
  if (country.empty() || outputName.empty() || inputName == outputName) {
    cout << "ERROR: invalid paths or query\n";
    return 1;
  }

  if (!readTours(inputName, tours, error)) {
    cout << error << endl;
    return 1;
  }

  report = buildReport(tours, country);

  if (!writeReport(outputName, report)) {
    cout << "ERROR write\n";
    return 1;
  }
  cout << report;

  return 0;
}

