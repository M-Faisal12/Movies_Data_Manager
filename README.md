🎬 Movies Data Manager Using Data Structures
📌 Project Overview
The Movies Data Manager is a high-performance movie management and recommendation system built to process the IMDb 5000 Movie Dataset.
The system efficiently stores, searches, and analyzes movie data using custom-implemented data structures, strictly without using the
Standard Template Library (STL).The project demonstrates practical applications of AVL Trees, Hash Tables, Graphs, BFS, and DFS to solve
real-world large-scale data problems.

🎯 Objectives
Process and manage 5,000+ movie records efficiently
Implement all data structures manually (no STL)
Enable fast movie search and retrieval
Build a graph-based recommendation system
Find the shortest path between two movies using BFS

🧠 Core Data Structures & Algorithms
📦 Data Structures
AVL Trees : Stores movies in sorted order which ensures O(log n) search complexity
Hash Table (Chaining) : Provides O(1) access to actors and genres.Links movies to actors and genres efficiently
Graphs    : Models relationships between movies.Nodes represent movies.Edges represent shared actors or genres
Linked Lists:  Store actors, genres, and their associated movies
Stacks & Queues: Used in DFS (recommendation system).Used in BFS (shortest path)

⚙️ System Architecture
AVL Tree acts as the primary storage for movie data
Hash Tables map actors and genres to their movies
Graph connects movies based on shared attributes
DFS generates movie recommendations
BFS computes the shortest path between movies

🔍 Features
🔎 Fast movie search by title
🎯 Movie recommendation based on actors and genres
🧭 Shortest path discovery between two movies
🧹 Data cleaning (removes noise, extra spaces, invalid characters)
⚡ Optimized time and space complexity

🧪 Results
Search Performance:
Instant results using AVL Trees (O(log n))
Shortest Path:
BFS correctly finds the minimum connection path between movies
Recommendations:
DFS explores connected movies and suggests related titles
Data Cleaning:
Successfully removed unnecessary columns and invalid data

📊 Time & Space Complexity
Search: O(log n)
Recommendations (DFS): O(V + E)
Shortest Path (BFS): O(V + E)
Actor/Genre Updates: O(log n)
Space Complexity: O(1) (pointer-based design)

📂 Dataset
IMDb 5000 Movie Dataset
Source: Kaggle
https://www.kaggle.com/datasets/carolzhangdc/imdb-5000-movie-dataset

🛠 Technologies Used
C / C++
Custom Data Structures
Graph Algorithms (BFS, DFS)
File Handling

📜 Acknowledgment
We would like to thank our instructors at FAST (NUCES) for their guidance and support in understanding and implementing complex data structures and algorithms.

📌 License
This project is developed for academic purposes as part of a Complex Computing / Data Structures course.
