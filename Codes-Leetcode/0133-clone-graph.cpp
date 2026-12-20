/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

#include <vector>
#include <unordered_map>
using namespace std;

class Solution {
private:
    // oldNode : newNode
    unordered_map<Node*, Node*> visited;

    Node* creating(Node* oriNode) {
        if (oriNode == nullptr) return nullptr;

        // 若節點已複製過 直接傳回已建好的節點指標 避免無窮遞迴
        if (visited.find(oriNode) != visited.end()) {
            return visited[oriNode];
        }

        Node* newNode = new Node(oriNode->val);
        visited[oriNode] = newNode;
        for (Node* item : oriNode->neighbors) {
            newNode->neighbors.push_back(creating(item));
        }

        return newNode;
    }

public:
    Node* cloneGraph(Node* node) {
        return creating(node);
    }
};
