Data Structures & Algorithms Project – Group Work  
Book reading:Design approach based on Chapter 23: System Design (Hemant Jain).It is the main 
course text book. Check in vlms or via the whatsapp channel. 
1. Overview 
Students will work in groups of 10  Each group will design and implement a mini-system that 
demonstrates core data structures and algorithms. Any programming language may be used. 
Each group must maintain one GitHub repository and submit an individual link to the group 
repository on the VLMS portal. Each group must also prepare a short demo video via youtube 
and upload it. 
2. Required Design Method 
All groups must follow the 5-step system design process described in Chapter 23 in Problem 
solving in Data Structures and Algorthmn using C++ by Hermant Jain. It is the main reference 
book. Check in VLMS 
1. Use Cases Generation 
2. Constraints and Analysis 
3. Basic Design 
4. Bottlenecks 
5. Scalability (iterate with bottlenecks until acceptable) 
In your report and README, explicitly label sections using the five steps above. 
3.  Data Structures & Algorithms Coverage 
Your implementation must clearly use and justify at least the following: 
• Hash table / map (fast lookup) 
• Stack (undo/history/backtracking) 
• Queue (buffering, scheduling, BFS) 
• Heap / priority queue OR balanced tree (priority handling, top-k, ordering) 
• Graph (BFS/DFS; Dijkstra optional depending on project) 
• Sorting + searching (at least one O(n log n) sort and one searching strategy) 
• Complexity analysis (Big-O) for major operations + a small benchmark 

4. GitHub, Submission, and Video Requirements 
Each group must: 
• Create one GitHub repository for the group (one repo per group of 10). 
• Use a clear naming convention, e.g., DSA-CH23-GROUP-01, DSA-CH23-GROUP-02, ... 
• Include a professional README with: problem statement, features, architecture diagram, 
how to run, sample inputs/outputs, and team member roles. 
• Commit history must show contributions across the team (not one final upload). 
• Every student must submit (individually) the GitHub repository link on the VLE/portal. 
• Record a 5–8 minute  you tube video showing: (i) the running system, (ii) data 
structures/algorithms used, (iii) scalability/bottleneck discussion, (iv) a short Q&A or demo 
walk-through. 

5. Project  
Theme A: Simplified Social Network (Facebook-lite) 
Choose/assign one variant to each group under this theme: 
• A1: Friends graph + mutual-friends recommendation (hash counts) 
• A2: Timeline feed generation (push vs pull) + caching strategy 
• A3: Post ranking using priority queue (top-k recent + likes) 
• A4: Content moderation queue (review pipeline) + audit log (stack) 
• A5: Scalable friend search/autocomplete (trie or indexed map) 

frontend; react vite
backend; flask and c++

demo webapp, pwa?

---

## 6. Simple Execution Plan (No-Overkill)

### Core Strategy
*   **Engine:** A single C++ program that handles the DSAs (Graph, Heap, Hash Map).
*   **Bridge:** Flask (Python) calls the C++ program and returns JSON.
*   **UI:** A basic React dashboard to show the data.

### DSA to Feature Mapping (Rubric Checklist)
1.  **Graph:** Store user relationships (Adjacency List).
2.  **Hash Table:** Fast lookup of User IDs to Profiles.
3.  **Heap (Priority Queue):** Sort the "News Feed" by most likes/recent.
4.  **Stack:** Track "Last 5 Actions" for an Undo/History feature.
5.  **Queue:** Handle incoming "Friend Requests" in a buffer.
6.  **Sorting:** Use QuickSort (O(n log n)) for organizing posts by time.
7.  **Searching:** Binary Search on a sorted list of usernames.

### Fast Task Distribution (10 People)
*   **Step 1 & 2 (2 People):** Write the "Use Cases" and "Constraints" sections for the README.
*   **Step 3 & 4 (2 People):** Draw a simple architecture diagram and list "Bottlenecks" (e.g., "memory limit with 1M users").
*   **C++ Core (3 People):**
    *   Person A: Implement the Graph & Hash Map.
    *   Person B: Implement the Heap & Sorting.
    *   Person C: Implement the Stack & Queue.
*   **Web Integration (2 People):**
    *   One person sets up a 5-route Flask API.
    *   One person builds a simple React UI with 3 pages (Login, Feed, Friends).
*   **Video & README (1 Person):** Compile everyone's notes into the final report and record the 5-minute demo.

---

## 7. Immediate Next Steps
1. Pick **Theme A1 (Friends Graph + Mutual Friends)** - it's the easiest to visualize.
2. Initialize the GitHub repo with a `src/cpp`, `src/backend`, and `src/frontend` folder.
3. Use ChatGPT/Gemini to boilerplate the C++ DSAs quickly, then manually tweak them to follow the "Chapter 23" style.