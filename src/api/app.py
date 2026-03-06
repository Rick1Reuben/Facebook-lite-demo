from flask import Flask, jsonify, request
import subprocess
import os
import json

app = Flask(__name__)

# Path to the compiled C++ executable
ENGINE_DIR = os.path.abspath(os.path.join(os.path.dirname(__file__), "../core"))
ENGINE_PATH = os.path.join(ENGINE_DIR, "engine.exe")

def run_engine_command(command, *args):
    """Runs the C++ engine and returns the output."""
    try:
        full_command = [ENGINE_PATH, command] + list(args)
        # Run from the engine directory so db.json is created there
        result = subprocess.run(full_command, capture_output=True, text=True, check=True, cwd=ENGINE_DIR)
        return result.stdout.strip()
    except Exception as e:
        print(f"Error running engine: {str(e)}")
        return None

@app.route('/api/posts', methods=['GET'])
def get_posts():
    output = run_engine_command("get_top_posts")
    if output:
        try:
            return jsonify({"posts": json.loads(output)})
        except:
            return jsonify({"posts": [], "error": "Failed to parse engine output"})
    return jsonify({"posts": [], "error": "Engine failed to run"})

@app.route('/api/posts', methods=['POST'])
def add_post():
    data = request.json
    content = data.get('content', '')
    userId = data.get('userId', 1)
    output = run_engine_command("add_post", str(userId), content)
    if output:
        return jsonify(json.loads(output))
    return jsonify({"status": "error"})

@app.route('/api/mutuals/<int:id1>/<int:id2>', methods=['GET'])
def get_mutuals(id1, id2):
    output = run_engine_command("get_mutuals", str(id1), str(id2))
    if output:
        try:
            return jsonify({"mutual_friends": json.loads(output)})
        except:
            return jsonify({"mutual_friends": [], "error": "Failed to parse engine output"})
    return jsonify({"mutual_friends": [], "error": "Engine failed to run"})

@app.route('/api/undo', methods=['POST'])
def undo_action():
    output = run_engine_command("undo")
    if output:
        try:
            return jsonify(json.loads(output))
        except:
            return jsonify({"message": output, "status": "partial_success"})
    return jsonify({"message": "Error running undo", "status": "error"})

@app.route('/api/posts/<int:post_id>/like', methods=['POST'])
def like_post(post_id):
    output = run_engine_command("like_post", str(post_id))
    return jsonify({"status": "success"})

@app.route('/api/friends/request', methods=['POST'])
def request_friend():
    from_id = request.json.get('fromId', 2)
    output = run_engine_command("request_friend", str(from_id))
    return jsonify(json.loads(output))

@app.route('/api/friends/process', methods=['POST'])
def process_request():
    output = run_engine_command("process_request")
    return jsonify(json.loads(output))

@app.route('/api/recommendations/<int:userId>', methods=['GET'])
def get_recommendations(userId):
    output = run_engine_command("get_recommendations", str(userId))
    if output:
        try:
            return jsonify({"recommendations": json.loads(output)})
        except:
            return jsonify({"recommendations": [], "error": "Failed to parse engine output"})
    return jsonify({"recommendations": [], "error": "Engine failed to run"})

@app.route('/api/users/search/<int:userId>', methods=['GET'])
def search_user(userId):
    output = run_engine_command("search_user", str(userId))
    if output:
        return jsonify({"user": json.loads(output)})
    return jsonify({"user": None, "error": "User not found"})

@app.route('/api/status', methods=['GET'])
def get_status():
    output = run_engine_command("get_top_posts")
    if output:
        return jsonify({"status": "online", "cpp_engine": "connected"})
    return jsonify({"status": "error", "cpp_engine": "disconnected"}), 500

if __name__ == '__main__':
    app.run(debug=True, host='0.0.0.0', port=5000)
