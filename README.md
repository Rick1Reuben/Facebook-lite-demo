# DSA-CH23-GROUP-FACEBOOK-LITE

A high-performance, mini-social network demonstration built to showcase core Data Structures and Algorithms (DSA) as per Chapter 23 System Design principles.

## 🚀 Overview
This project bridges a modern React frontend with a high-performance C++ logic engine via a Python/Flask API. It demonstrates real-world applications of fundamental data structures in a social media context.

## 🛠️ Tech Stack
- **Frontend**: React (Vite) + Lucide Icons
- **Backend Bridge**: Python 3 + Flask
- **Core Engine**: C++ 17 (G++)
- **Persistence**: Flat-file JSON (`db.json`)

## 🧠 Data Structures & Algorithms Coverage

| Feature | Data Structure | Algorithm | Rationale |
| :--- | :--- | :--- | :--- |
| **User Search** | Hash Map / Vector | **Binary Search** | $O(\log N)$ search complexity for finding users by ID. |
| **News Feed** | **Max-Heap** | Priority Queue | Ensures the most "liked" posts are prioritized at the top. |
| **Friendships** | **Graph** | Adjacency List | Standard representation for sparse social networks. |
| **Mutual Friends** | Hash Map | Intersection | Finds commonalities between adjacency lists in $O(1)$ average. |
| **Undo System** | **Stack** | LIFO | Backtracks the last data operation (e.g., removing a post). |
| **Friend Requests**| **Queue** | FIFO | Buffers incoming requests for sequential processing. |
| **Feed Ranking** | Vector | **QuickSort** | $O(N \log N)$ sorting of posts by chronological timestamp. |

## 🏗️ 5-Step System Design (Hemant Jain Chapter 23)

### 1. Use Cases
- User creation and ID-based lookup.
- Friendship establishment and mutual friend discovery.
- Content creation with ranking based on engagement (likes).
- Action history management (Undo).

### 2. Constraints and Analysis
- Designed for $O(1)$ lookups where possible (Hash Maps).
- Memory-efficient graph storage (Adjacency Lists vs Matrices).
- Persistent storage to ensure data survives process restarts.

### 3. Basic Design
- **Engine**: Stateless logic handler that loads/saves `db.json` on every request.
- **Bridge**: Flask handles subprocess execution of the C++ binary.
- **UI**: State-driven React application with real-time "DSA Log" monitoring.

### 4. Bottlenecks
- File I/O: Parsing `db.json` on every request becomes slow as N grows.
- Subprocess overhead: Spawning a new process for every API call.

### 5. Scalability
- Future iteration: Replace `db.json` with a dedicated DB like SQLite.
- Implementation of a persistent C++ daemon to avoid subprocess overhead.

## 🏃 How to Run

### 1. Compile the C++ Engine
```powershell
cd src/core
g++ -o engine.exe main.cpp
```

### 2. Start the Flask Backend
```powershell
cd src/api
pip install flask
python app.py
```

### 3. Start the React Frontend
```powershell
cd src/web
npm install
npm run dev
```

## 🎥 Presentation Guide
1. **The Feed**: Like a post at the bottom until it jumps to the top (**Heap**).
2. **The Search**: Enter a User ID (1-10) in the top search bar (**Binary Search**).
3. **The Undo**: Create a post and click Undo (**Stack**).
4. **The Recommendations**: Check the right sidebar for mutual friend suggestions (**A1 Graph Logic**).
5. **The Logs**: Observe the sidebar log to see the C++ engine's real-time responses.
