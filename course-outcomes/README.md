# Early activity and course outcomes

**Does the timing of online activity tell us more than a total click count?**

[Open the executed notebook](analysis.ipynb) · Python · pandas · logistic regression · bootstrap

For this team project, the analysis used the first 28 days of activity in an Open University course. Two logistic regressions trained on 1,978 enrollments in 2013 were evaluated on 1,745 different students in 2014. One used click volume alone. The other added measures of regularity.

## Results

At a 0.50 cutoff the expanded model identified 64 more eventual failures or withdrawals and flagged 76 more successful students. With only 395 outreach slots, it identified 262 cases versus 264 for clicks alone. The value of the extra features depends on how the model is used.

![ROC curves for the two student outcome models](result.png)

The paired 95% bootstrap interval for the AUC difference includes zero.

## Reproduce the analysis

Follow the [environment setup](../README.md#running-the-notebooks) and open [analysis.ipynb](analysis.ipynb) in JupyterLab. Run all cells from the top.

The notebook downloads the [Open University Learning Analytics Dataset](https://doi.org/10.24432/C5KK69) from UCI if the archive is absent. For offline use, place the original archive beside the notebook as `oulad.zip`. Source credit goes to Kuzilek, Hlosta and Zdrahal (2015), CC BY 4.0. Only aggregate outputs are included.
