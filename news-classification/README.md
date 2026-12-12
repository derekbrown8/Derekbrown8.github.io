# BBC news classification

**Can a classifier recognize a news section without seeing copies of the same story in training?**

[Open the executed notebook](analysis.ipynb) · Python · scikit-learn · TF-IDF · SQLite

The corpus contained 124 repeat copies after normalizing case and spacing. I kept each set of copies together, trained five classifiers on the same 1,541 articles and compared them on 386 unseen articles.

## Results

The linear support vector machine classified 372 of 386 articles correctly. Its macro F1 of 0.948 gives each category equal weight, including politics, which had just 24 test articles. A second publisher would be a useful test of how well the model generalizes.

![Article counts by topic in the course sample](result.png)

The smallest category has fewer than a quarter as many articles as the largest.

## Reproduce the analysis

Follow the [environment setup](../README.md#running-the-notebooks) and open [analysis.ipynb](analysis.ipynb) in JupyterLab. Run all cells from the top.

Supply the original 1,927-document course subset as `BBC News.zip` or a `BBC News` folder beside the notebook. Use UTF-8 .txt files in business, entertainment, politics, sport and tech subfolders. SQLite must support the FTS3 Porter tokenizer. A different corpus will give different scores.
