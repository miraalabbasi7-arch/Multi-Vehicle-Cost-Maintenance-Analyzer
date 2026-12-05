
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
