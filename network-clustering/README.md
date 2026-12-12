# Finding communities in a social network

**Can the structure of a friendship network predict how a club will split?**

[Open the executed notebook](analysis.ipynb) · Python · NetworkX · NumPy · spectral clustering

I formed the graph Laplacian and separated members by the sign of its second eigenvector. I used the historical group labels to evaluate the partition after computing it.

## Results

The partition disagreed with the historical split for members 3 and 9. It cut 10 friendships, one fewer than the observed split. Minimizing broken ties can still miss individual decisions.

![Predicted and observed club memberships with the two disagreements circled](result.png)

Red rings mark the two members assigned to different groups.

## Reproduce the analysis

Follow the [environment setup](../README.md#running-the-notebooks) and open [analysis.ipynb](analysis.ipynb) in JupyterLab. Run all cells from the top.

The notebook reconstructs the course version of Zachary’s karate club from `networkx.karate_club_graph()`. It uses one-based labels, ignores weights and removes the tie between 23 and 34 to match the 77-edge course graph. The graph and labels were checked against the original files.
