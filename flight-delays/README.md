# Seasonal patterns in flight delays

**Did a typical flight arrive eleven minutes later in summer?**

[Open the executed notebook](analysis.ipynb) · Python · pandas · Matplotlib

Across 160,754 departures on five carriers in 2013, I compared January and February with June and July. I excluded missing arrival delays from the comparison and counted observations per flight number to put extreme averages in context.

## Results

The mean shifted from 0.36 minutes early to 10.93 minutes late. The median moved from six minutes early to five minutes early. Late arrivals rose from 36.2% to 42.1%. These four months describe one sample and cannot isolate weather or season as the cause.

![Monthly mean arrival delays in minutes](result.png)

Blue marks the winter months in the comparison. Orange marks the summer months.

## Reproduce the analysis

Follow the [environment setup](../README.md#running-the-notebooks) and open [analysis.ipynb](analysis.ipynb) in JupyterLab. Run all cells from the top.

Place the original 2013 course sample in `flights.csv` beside the notebook. The required columns are `year`, `month`, `carrier`, `flight`, `origin`, `dep_delay` and `arr_delay`. Delay units are minutes. The original sample covers AA, AS, DL, UA and US.
