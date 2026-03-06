# Facebook-Lite: Comprehensive DSA Group Guide

This guide is designed to help the group explain the system architecture and the specific Data Structures used to meet the course requirements.

---

## 1. System Design: The "Why"
**Why use this 3-tier approach?**
A social network needs a professional interface (React), a secure way to communicate (Flask), and a high-performance logic engine (C++). By separating these, we follow the **Model-View-Controller (MVC)** pattern.

---

## 2. Core Data Structures (The Rubric Checklist)

### 🟢 Graph (Adjacency List)
*   **Implementation**: `std::vector<int> friends` inside the `User` struct.
*   **DSA Concept**: Every user is a "Node," and the friend list represents "Edges." 
*   **Algorithm**: **BFS (Breadth-First Search)** logic is used to find "Mutual Friends." We check the neighbors of User A and the neighbors of User B to find the intersection.

### 🟢 Max-Heap (Priority Queue)
*   **Implementation**: `std::priority_queue` in `getTopKPosts`.
*   **Usage**: News Feed Ranking.
*   **Why?**: To show the "most popular" posts first. A Heap is the most efficient way to maintain a sorted order based on priority (Likes). 
*   **Complexity**: $O(1)$ to find the top post, $O(\log N)$ to maintain the heap.

### 🟢 Stack (LIFO)
*   **Implementation**: `std::stack<std::string> actionHistory`.
*   **Usage**: The **Undo** button.
*   **Why?**: Stacks are the standard way to implement "Backtracking" or "Undo" because the last thing you did is the first thing you want to reverse.

### 🟢 Queue (FIFO)
*   **Implementation**: `std::queue<int> friendRequests`.
*   **Usage**: Friend Request Buffer.
*   **Why?**: Queues ensure fairness. We process requests in the order they were received (**First-In, First-Out**).

### 🟢 Hash Map (O(1) Lookup)
*   **Implementation**: `std::unordered_map<int, User*> userDatabase`.
*   **Usage**: Instant User Search.
*   **Why?**: We don't want to loop through a million users to find one ID ($O(N)$). The Hash Map allows us to jump straight to the data using a Key ($O(1)$).

---

## 3. The Lifecycle of a "Like" (The Demo Story)
When the user clicks the "Like" button in the Browser:
1.  **React** sends an HTTP POST request to `/api/posts/1/like`.
2.  **Flask** receives the request and runs: `engine.exe like_post 1`.
3.  **C++ Engine**:
    *   **Loads** the `db.json` into the **Hash Map**.
    *   **Searches** for Post #1.
    *   **Increments** the `likes` variable.
    *   **Saves** the updated data back to `db.json`.
4.  **React** then calls `fetchPosts()`.
5.  **C++ Engine** runs `get_top_posts`, which builds a **Max-Heap** and returns the posts in their new "Popularity" order.
6.  **The UI** updates instantly, and the user sees the post move or its counter increase.

---

## 4. Complexity Analysis for your Report

| Operation | DS/Algorithm | Time Complexity |
| :--- | :--- | :--- |
| **Friend Search** | Hash Map | $O(1)$ (Average) |
| **Undo Action** | Stack | $O(1)$ |
| **Process Request** | Queue | $O(1)$ |
| **Ranking Feed** | Max-Heap | $O(N \log N)$ (Total Sort) |
| **Mutual Friends** | Graph Adjacency | $O(F1 \times F2)$ (Where F is friend count) |

---

## 5. Technical Q&A (Be prepared!)
*   **Q: Why save to db.json?** 
    *   A: Because C++ variables are stored in RAM; they disappear when the program closes. `db.json` provides "Persistence" so our data survives a restart.
*   **Q: Why not put the logic in Python?**
    *   A: This is a DSA course. C++ gives us fine-grained control over memory and allows us to demonstrate the actual implementation of pointers, heaps, and graphs.
*   **Q: How does the "DSA Log" work?**
    *   A: It captures the "Standard Output" (what C++ prints to the console) and displays it in the UI so the examiner can see the "Brain" working.

---

## 6. How the UI Proves the C++ Engine is Working
During the demo, use these four UI elements to prove the C++ backend is active:

1.  **The DSA Log (Sidebar)**: 
    *   **What to show**: Every time you click "Like" or "Add Post," watch the green text box on the left.
    *   **The Proof**: It prints "Heap Sort Triggered" or "Stack Push." This message is generated *inside* C++ and passed through Flask to the UI. It's the real-time heartbeat of the engine.

2.  **Heap-Based Ranking**: 
    *   **What to show**: Find a post with few likes at the bottom. Click "Like" multiple times.
    *   **The Proof**: Once its like count exceeds the post above it, it will jump to the top. This proves the C++ `priority_queue` (Heap) is re-sorting the data every time the feed is fetched.

3.  **The Undo History (Stack)**:
    *   **What to show**: Create a post, then click the **Undo (Stack)** button.
    *   **The Proof**: The post will disappear, and the log will say exactly what was popped from the stack. This demonstrates **LIFO** (Last-In-First-Out) logic.

4.  **Friend Recommendations (A1)**:
    *   **What to show**: Look at "People You May Know."
    *   **The Proof**: These aren't random. The C++ engine uses a **Hash Map** to count which "friends of friends" you have the most in common with. It's a graph-traversal algorithm running in the background.
