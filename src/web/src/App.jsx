import { useState, useEffect, useRef } from 'react';
import { 
  Home, Users, Tv, Store, LayoutGrid, Search, Plus, 
  ThumbsUp, MessageCircle, Share2, Undo2, Terminal,
  User as UserIcon, Bell, Menu, X, ArrowUpCircle
} from 'lucide-react';
import './App.css';

function App() {
  const [posts, setPosts] = useState([]);
  const [mutuals, setMutuals] = useState([]);
  const [dsaLogs, setDsaLogs] = useState(["C++ Engine Initialized...", "Loading Graph...", "Loading Heap..."]);
  const [isModalOpen, setIsModalOpen] = useState(false);
  const [newPostContent, setNewPostContent] = useState('');
  const [searchId, setSearchId] = useState('');
  const logContainerRef = useRef(null);

  const addLog = (msg) => {
    setDsaLogs(prev => [...prev.slice(-15), `> ${msg}`]);
  };

  const fetchPosts = async () => {
    try {
      const res = await fetch('/api/posts');
      const data = await res.json();
      setPosts(data.posts || []);
      addLog(`Heap Sort: Fetched ${data.posts?.length || 0} posts ranked by priority.`);
    } catch (e) { addLog("Error fetching posts from C++"); }
  };

  const fetchMutuals = async () => {
    try {
      const res = await fetch('/api/recommendations/1');
      const data = await res.json();
      setMutuals(data.recommendations || []);
      addLog(`A1 Recommendation: Calculated using Hash Map mutual counts.`);
    } catch (e) { addLog("Error fetching recommendations"); }
  };

  const handleLike = async (postId) => {
    try {
      await fetch(`/api/posts/${postId}/like`, { method: 'POST' });
      addLog(`Heap Sort Trigger: Liked post #${postId}. Re-sorting feed.`);
      fetchPosts();
    } catch (e) { addLog("Like failed"); }
  };

  const handleAddFriend = async (id) => {
    try {
      const res = await fetch('/api/friends/request', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ fromId: id })
      });
      const data = await res.json();
      addLog(`Queue Push: Friend request from User ${id} added to buffer. Queue size: ${data.count}`);
    } catch (e) { addLog("Friend request failed"); }
  };

  const handleProcessRequest = async () => {
    try {
      const res = await fetch('/api/friends/process', { method: 'POST' });
      const data = await res.json();
      if (data.id !== -1) {
        addLog(`Queue Pop: Accepted friend request from User ${data.id}.`);
      } else {
        addLog("Queue Empty: No pending friend requests.");
      }
    } catch (e) { addLog("Process request failed"); }
  };

  const handlePostSubmit = async () => {
    if (!newPostContent.trim()) return;
    try {
      await fetch('/api/posts', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ content: newPostContent, userId: 1 })
      });
      addLog(`Stack Push: Added new post to database.`);
      setNewPostContent('');
      setIsModalOpen(false);
      fetchPosts();
    } catch (e) { addLog("Failed to push to C++ stack"); }
  };

  const handleUndo = async () => {
    try {
      const res = await fetch('/api/undo', { method: 'POST' });
      const data = await res.json();
      addLog(`Stack Pop: ${data.message}`);
      fetchPosts();
    } catch (e) { addLog("Undo failed"); }
  };

  const handleSearch = async () => {
    if (!searchId) return;
    try {
      const res = await fetch(`/api/users/search/${searchId}`);
      const data = await res.json();
      if (data.user) {
        addLog(`Binary Search Success: Found ${data.user.name} (ID: ${data.user.id})`);
      } else {
        addLog(`Binary Search: User ID ${searchId} not found.`);
      }
    } catch (e) { addLog("Search failed"); }
  };

  useEffect(() => {
    fetchPosts();
    fetchMutuals();
  }, []);

  useEffect(() => {
    if (logContainerRef.current) {
      logContainerRef.current.scrollTop = logContainerRef.current.scrollHeight;
    }
  }, [dsaLogs]);

  return (
    <div className="App">
      {/* Navbar */}
      <nav className="navbar">
        <div className="nav-left">
          <div style={{color: '#1877f2', fontSize: '2rem', fontWeight: 'bold', letterSpacing: '-1px'}}>facebook</div>
          <div className="search-bar">
            <Search size={18} color="#65676b" />
            <input 
              type="text" 
              placeholder="Binary Search User ID" 
              value={searchId}
              onChange={(e) => setSearchId(e.target.value)}
              onKeyDown={(e) => e.key === 'Enter' && handleSearch()}
            />
          </div>
        </div>
        <div className="nav-right">
          <div className="avatar" style={{background: '#e4e6eb'}}><Menu size={20} /></div>
          <div className="avatar" style={{background: '#e4e6eb'}}><Bell size={20} /></div>
          <div className="avatar" style={{background: '#1877f2', color: 'white'}}><UserIcon size={20} /></div>
        </div>
      </nav>

      <div className="main-container">
        {/* Left Sidebar */}
        <aside className="sidebar-left">
          <div className="sidebar-item">
            <div className="avatar" style={{background: '#1877f2', color: 'white'}}><UserIcon size={24} /></div>
            <span>Alice Johnson</span>
          </div>
          <div className="sidebar-item">
            <Users size={24} color="#1877f2" />
            <span>Friends</span>
          </div>
          <div className="sidebar-item">
            <LayoutGrid size={24} color="#1877f2" />
            <span>Groups</span>
          </div>
          <div className="sidebar-item">
            <Store size={24} color="#1877f2" />
            <span>Marketplace</span>
          </div>
          <div className="sidebar-item">
            <Tv size={24} color="#1877f2" />
            <span>Watch</span>
          </div>
          <hr style={{margin: '12px 0', border: 'none', borderBottom: '1px solid #ddd'}} />
          <div style={{fontWeight: 600, color: '#65676b', padding: '8px'}}>DSA Log (C++ Backend)</div>
          <div className="dsa-log" ref={logContainerRef}>
            {dsaLogs.map((log, i) => <div key={i}>{log}</div>)}
          </div>
        </aside>

        {/* Middle Feed */}
        <main className="feed">
          {/* Stories */}
          <div className="story-row">
            <div className="story-card" style={{backgroundImage: 'url(https://picsum.photos/200/300?sig=10)'}}>
              <div className="story-avatar-wrap"><div className="avatar"><Plus color="#1877f2" /></div></div>
              <div style={{position: 'absolute', bottom: 10, left: 10, color: 'white', fontWeight: 600}}>Create Story</div>
            </div>
            {[1, 2, 3].map(i => (
              <div key={i} className="story-card" style={{backgroundImage: `url(https://picsum.photos/200/300?sig=${i+20})`}}>
                <div className="story-avatar-wrap" style={{borderColor: '#1877f2'}}><div className="avatar" style={{background: '#ddd'}}><UserIcon size={16} /></div></div>
                <div style={{position: 'absolute', bottom: 10, left: 10, color: 'white', fontWeight: 600}}>User {i+5}</div>
              </div>
            ))}
          </div>

          {/* Composer */}
          <div className="card">
            <div className="feed-composer">
              <div className="avatar" style={{background: '#1877f2', color: 'white'}}><UserIcon size={20} /></div>
              <div className="composer-input" onClick={() => setIsModalOpen(true)}>
                What's on your mind, Alice?
              </div>
            </div>
            <div style={{display: 'flex', marginTop: 12, paddingTop: 12, borderTop: '1px solid #eee'}}>
              <div className="post-action-btn" onClick={handleUndo} style={{color: '#f02849'}}>
                <Undo2 size={20} /> <strong>Undo (Stack)</strong>
              </div>
              <div className="post-action-btn" onClick={fetchPosts} style={{color: '#45bd62'}}>
                <ArrowUpCircle size={20} /> <strong>Sort (Heap)</strong>
              </div>
            </div>
          </div>

          {/* Posts */}
          {posts.map(post => (
            <div key={post.id} className="card">
              <div className="post-header">
                <div className="post-author">
                  <div className="avatar" style={{background: post.userId % 2 === 0 ? '#f02849' : '#1877f2', color: 'white'}}>
                    <UserIcon size={20} />
                  </div>
                  <div>
                    <div className="post-author-name">User {post.userId}</div>
                    <div className="post-meta">Just now · 🌎</div>
                  </div>
                </div>
                <Menu size={20} color="#65676b" />
              </div>
              <div className="post-content">{post.content}</div>
              <div className="post-stats" style={{fontSize: '0.9rem', color: '#65676b', display: 'flex', justifyContent: 'space-between'}}>
                <div>👍 ❤️ 😮 {post.likes + 12}</div>
                <div>{post.id * 2} Comments</div>
              </div>
              <div className="post-actions">
                <div className="post-action-btn" onClick={() => handleLike(post.id)}><ThumbsUp size={20} /> Like</div>
                <div className="post-action-btn"><MessageCircle size={20} /> Comment</div>
                <div className="post-action-btn"><Share2 size={20} /> Share</div>
              </div>
            </div>
          ))}
        </main>

        {/* Right Sidebar */}
        <aside className="sidebar-right">
          <div className="card">
            <div style={{display: 'flex', justifyContent: 'space-between', marginBottom: 12}}>
              <span style={{fontWeight: 600, color: '#65676b'}}>People You May Know (A1)</span>
            </div>
            {mutuals.length > 0 ? mutuals.map(id => (
              <div key={id} style={{display: 'flex', alignItems: 'center', gap: 12, marginBottom: 12}}>
                <div className="avatar" style={{background: '#ddd'}}><UserIcon size={20} /></div>
                <div style={{flex: 1}}>
                  <div style={{fontWeight: 600}}>User {id}</div>
                  <div style={{fontSize: '0.8rem', color: '#65676b'}}>Shared mutual friends</div>
                  <div style={{display: 'flex', gap: 4, marginTop: 4}}>
                    <button className="btn-primary" style={{padding: '4px 8px', fontSize: '0.8rem'}} onClick={() => handleAddFriend(id)}>Add Friend</button>
                    <button className="btn-secondary" style={{padding: '4px 8px', fontSize: '0.8rem'}}>Remove</button>
                  </div>
                </div>
              </div>
            )) : (
              <div style={{color: '#65676b', fontSize: '0.9rem'}}>No recommendations found in graph.</div>
            )}
          </div>
          
          <div className="card">
            <div style={{fontWeight: 600, color: '#65676b', marginBottom: 12}}>Course Tech Stack</div>
            <div style={{display: 'flex', flexDirection: 'column', gap: 8, fontSize: '0.9rem'}}>
              <div style={{display: 'flex', alignItems: 'center', gap: 8}}><Terminal size={16} /> C++ Core Engine</div>
              <div style={{display: 'flex', alignItems: 'center', gap: 8}}><Terminal size={16} /> Python/Flask API</div>
              <div style={{display: 'flex', alignItems: 'center', gap: 8}}><Terminal size={16} /> React/Vite Frontend</div>
            </div>
            <button 
              className="btn-secondary" 
              style={{width: '100%', marginTop: 12, fontSize: '0.8rem'}}
              onClick={handleProcessRequest}
            >
              PROCESS NEXT REQUEST (QUEUE)
            </button>
          </div>
        </aside>
      </div>

      {/* Post Modal */}
      {isModalOpen && (
        <div className="modal-overlay">
          <div className="modal-content">
            <div className="modal-header">
              <h3>Create Post</h3>
              <div className="avatar" style={{cursor: 'pointer'}} onClick={() => setIsModalOpen(false)}><X size={20} /></div>
            </div>
            <div className="modal-body">
              <div style={{display: 'flex', alignItems: 'center', gap: 10, marginBottom: 12}}>
                <div className="avatar" style={{background: '#1877f2', color: 'white'}}><UserIcon size={20} /></div>
                <div style={{fontWeight: 600}}>Alice Johnson</div>
              </div>
              <textarea 
                placeholder="What's on your mind, Alice?" 
                value={newPostContent}
                onChange={(e) => setNewPostContent(e.target.value)}
                autoFocus
              />
              <button 
                className="btn-primary" 
                style={{width: '100%', padding: '10px', fontSize: '1rem'}}
                onClick={handlePostSubmit}
              >
                Post to C++ Engine
              </button>
            </div>
          </div>
        </div>
      )}
    </div>
  );
}

export default App;
