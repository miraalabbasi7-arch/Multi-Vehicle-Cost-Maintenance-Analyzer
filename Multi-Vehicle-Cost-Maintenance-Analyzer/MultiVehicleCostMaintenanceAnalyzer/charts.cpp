#include <cmath>
#include "charts.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <algorithm>
#include <optional>
#include <sstream>
#include <iomanip>

using namespace std;

void drawBarChart(
    const string& title,
    const ChartData& data,
    const string& xAxisLabel,
    const string& yAxisLabel)
{
    // 1. Validate chart data
    if (data.values.empty() ||
        data.labels.size() != data.values.size())
    {
        cout << "Error: Invalid chart data!\n";
        return;
    }

    for (double value : data.values)
    {
        if (value < 0)
        {
            cout << "Error: Negative values are not supported!\n";
            return;
        }
    }

    // 2. Create the graphics window
    sf::RenderWindow window(
        sf::VideoMode({ 1000u, 700u }),
        title
    );

    // 3. Load the font
    sf::Font font;

    if (!font.openFromFile("Graphics/fonts/DejaVuSans.ttf"))
    {
        cerr << "Error: Could not load font!\n";
        return;
    }

    // 4. Define chart dimensions
    const float left = 130.f;
    const float top = 110.f;
    const float plotWidth = 800.f;
    const float plotHeight = 430.f;

    // 5. Find the maximum value
    double maxValue = *max_element(
        data.values.begin(),
        data.values.end()
    );

    if (maxValue == 0)
        maxValue = 1;

    // 6. Calculate bar spacing
    float slotWidth =
        plotWidth / static_cast<float>(data.values.size());

    float barWidth = slotWidth * 0.6f;

    // 7. Create chart title
    sf::Text titleText(font, title, 28);
    titleText.setFillColor(sf::Color::Black);
    titleText.setPosition({ left, 25.f });

    // 8. Create axis titles
    sf::Text xLabel(font, xAxisLabel, 18);
    xLabel.setFillColor(sf::Color::Black);
    xLabel.setPosition({ left + 250.f, 625.f });

    sf::Text yLabel(font, yAxisLabel, 18);
    yLabel.setFillColor(sf::Color::Black);
    yLabel.setPosition({ 10.f, 75.f });

    // 9. Main window loop
    while (window.isOpen())
    {
        while (const optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        window.clear(sf::Color(245, 245, 245));

        // 10. Draw chart title and axis titles
        window.draw(titleText);
        window.draw(xLabel);
        window.draw(yLabel);

        // 11. Draw grid lines and Y-axis values
        for (int i = 0; i <= 5; i++)
        {
            float y = top + (plotHeight / 5) * i;

            sf::RectangleShape gridLine(
                { plotWidth, 1.f }
            );

            gridLine.setPosition({ left, y });
            gridLine.setFillColor(
                sf::Color(210, 210, 210)
            );

            window.draw(gridLine);

            // Calculate the value for this grid line
            double tickValue =
                maxValue - (maxValue / 5) * i;

            ostringstream number;
            number << fixed << setprecision(1) << tickValue;

            sf::Text tickText(font, number.str(), 13);
            tickText.setFillColor(sf::Color::Black);
            tickText.setPosition({ 65.f, y - 10.f });

            window.draw(tickText);
        }

        // 12. Draw chart axes
        sf::RectangleShape yAxis(
            { 2.f, plotHeight }
        );

        yAxis.setPosition({ left, top });
        yAxis.setFillColor(sf::Color::Black);

        sf::RectangleShape xAxis(
            { plotWidth, 2.f }
        );

        xAxis.setPosition({ left, top + plotHeight });
        xAxis.setFillColor(sf::Color::Black);

        window.draw(yAxis);
        window.draw(xAxis);

        // 13. Draw bars, category labels and values
        for (size_t i = 0; i < data.values.size(); i++)
        {
            float barHeight =
                static_cast<float>(
                    (data.values[i] / maxValue) * plotHeight
                    );

            sf::RectangleShape bar(
                { barWidth, barHeight }
            );

            float x =
                left + (slotWidth * i) +
                (slotWidth - barWidth) / 2;

            float y =
                top + plotHeight - barHeight;

            bar.setPosition({ x, y });
            bar.setFillColor(
                sf::Color(55, 125, 190)
            );

            window.draw(bar);

            // Draw category label
            sf::Text labelText(
                font,
                data.labels[i],
                14
            );

            labelText.setFillColor(sf::Color::Black);
            labelText.setPosition({
                x,
                top + plotHeight + 10.f
                });

            window.draw(labelText);

            // Draw numerical value above the bar
            ostringstream number;

            number << fixed
                << setprecision(1)
                << data.values[i];

            sf::Text valueText(
                font,
                number.str(),
                14
            );

            valueText.setFillColor(sf::Color::Black);
            valueText.setPosition({
                x,
                y - 25.f
                });

            window.draw(valueText);
        }

        // 14. Display everything
        window.display();
    }
}




void drawLineGraph(
	const string& title,
	const ChartData& data,
	const string& xAxisLabel,
	const string& yAxisLabel)
{
	// 1. Validate chart data
    if (data.labels.empty() || data.values.empty()) {
       
		cerr << " Error: No data to draw.\n";
        return;
    }

	if (data.labels.size() != data.values.size()) {
		cerr << " Error: Labels and values size mismatch.\n";
		return;
	}

    for (double v: data.values) {
        if (v < 0) {
            cerr << " Error: Values must be positive.\n";
            return;
        }
    }


	const unsigned int windowWidth = 1000;
	const unsigned int windowHeight = 700;

    sf::RenderWindow window(sf::VideoMode({ windowWidth, windowHeight }), title);
    window.setFramerateLimit(60);


    sf::Font font;
    if (!font.openFromFile("Graphics/fonts/DejaVuSans.ttf")) {
        cerr << " Error: Could not load font.\n";
        return;
    }


    const  float chartLeft = 110.f;
	const float charRight = windowWidth - 60.f;
	const float charTop = 110.f;
	const float chartbottom = windowHeight - 130.f;
	const float chartWidth = charRight - chartLeft;
	const float chartHeight = chartbottom - charTop;


	double maxValue = *max_element(data.values.begin(), data.values.end());

    if(maxValue <=0)
		maxValue = 1;


    auto makeText = [&](const string& str, unsigned int size,
        sf::Color color, float x, float y)
        {
            sf::Text t(font, str, size);
            t.setFillColor(color);
            t.setPosition({ x, y });
            return t;
        };


    auto drawSegment = [&](sf::Vector2f a, sf::Vector2f b,
        float thickness, sf::Color color)
        {
            float dx = b.x - a.x;
            float dy = b.y - a.y;
            float length = sqrt(dx * dx + dy * dy);

            sf::RectangleShape line({ length, thickness });
            line.setOrigin({ 0.f, thickness / 2.f });
            line.setPosition(a);
            line.setRotation(sf::radians(atan2(dy, dx)));
            line.setFillColor(color);
            window.draw(line);
        };

	auto FormatNumber = [](double value)
		{
			ostringstream oss;
			oss << fixed << setprecision(1) << value;
			return oss.str();
		};


    size_t n = data.values.size();
    vector<sf::Vector2f> points;

    for (size_t i = 0; i < n; i++)
    {
        float x = chartLeft + chartWidth * (static_cast<float>(i) + 0.5f) / n;                                                       
        float y = chartbottom - static_cast<float>(data.values[i] / maxValue) * chartHeight;
        points.push_back({ x, y });
    }

    const sf::Color lineColor(55, 126, 184);

   
    auto formatNumber = [](double value)
        {
            ostringstream out;
            out << fixed << setprecision(1) << value;
            return out.str();
        };


    while (window.isOpen()) {
    
		while (const optional event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>()) {
				window.close();
			}
		}
        window.clear(sf::Color(245, 245, 245));
        
		window.draw(makeText(title, 28, sf::Color::Black, chartLeft, 25.f));


        const int ticks = 5;
        for (int i = 0; i <= ticks; i++) {
        
            float y = chartbottom - (chartHeight * i / ticks);
            double tickValue = maxValue * i / ticks;

            sf::RectangleShape grid({ chartWidth, 1.f });
            grid.setPosition({ chartLeft, y });
            grid.setFillColor(sf::Color(210, 210, 210));
            window.draw(grid);

            window.draw(makeText(formatNumber(tickValue), 13,
                sf::Color::Black, chartLeft - 50.f, y - 9.f));

        
        
        }


        sf::RectangleShape yAxis({ 2.f, chartHeight });
        yAxis.setPosition({ chartLeft, charTop });
        yAxis.setFillColor(sf::Color::Black);
        window.draw(yAxis);

        sf::RectangleShape xAxis({ chartWidth, 2.f });
        xAxis.setPosition({ chartLeft, chartbottom });
        xAxis.setFillColor(sf::Color::Black);
        window.draw(xAxis);



        for (size_t i = 0; i + 1 < n; i++)
            drawSegment(points[i], points[i + 1], 3.f, lineColor);

        
        for (size_t i = 0; i < n; i++)
        {
            sf::CircleShape dot(6.f);
            dot.setOrigin({ 6.f, 6.f });
            dot.setPosition(points[i]);
            dot.setFillColor(lineColor);
            window.draw(dot);

            window.draw(makeText(formatNumber(data.values[i]), 14,
                sf::Color::Black, points[i].x - 15.f, points[i].y - 30.f));

            window.draw(makeText(data.labels[i], 14,
                sf::Color::Black, points[i].x - 15.f, chartbottom + 10.f));
        }

        
        window.draw(makeText(xAxisLabel, 18, sf::Color::Black,
            chartLeft + chartWidth / 2.f - 40.f, chartbottom + 60.f));
        window.draw(makeText(yAxisLabel, 18, sf::Color::Black,
            20.f, charTop - 35.f));

        window.display();
    }

    
    
    }
