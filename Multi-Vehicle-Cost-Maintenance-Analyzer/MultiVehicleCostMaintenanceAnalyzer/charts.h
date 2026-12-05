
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


#endif

