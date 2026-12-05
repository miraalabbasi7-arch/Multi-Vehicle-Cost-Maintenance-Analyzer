
#ifndef CHARTS_H
#define CHARTS_H

#include <vector>
#include <string>

using namespace std;

struct ChartData
{
    vector<string> labels;
    vector<double> values;
};



void drawBarChart(
    const string& title,
	const ChartData& data,
	const string& xAxisLabel,
	const string& yAxisLabel	
);



void drawLineGraph(
	const string& title,
	const ChartData& data,
	const string& xAxisLabel,
	const string& yAxisLabel
);

struct MultiSeriesData
{
    vector<string> labels;            // shared X labels (months)
    vector<string> seriesNames;       // one name per line (vehicle names)
    vector<vector<double>> values;    // values[s][m] = line s, month m
};

void drawMultiLineGraph(
    const string& title,
    const MultiSeriesData& data,
    const string& xAxisLabel,
    const string& yAxisLabel
);


#endif

