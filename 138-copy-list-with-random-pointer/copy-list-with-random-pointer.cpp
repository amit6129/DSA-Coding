/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};
*/

class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (!head) return nullptr;

        // Step 1: Create cloned nodes and interleave them with original nodes.
        // Original: A -> B -> C
        // Interleaved: A -> A' -> B -> B' -> C -> C'
        Node* curr = head;
        while (curr) {
            Node* copy = new Node(curr->val);
            copy->next = curr->next;
            curr->next = copy;
            curr = copy->next;
        }

        // Step 2: Assign random pointers for the cloned nodes.
        curr = head;
        while (curr) {
            if (curr->random) {
                curr->next->random = curr->random->next;
            }
            curr = curr->next->next;
        }

        // Step 3: Separate the interleaved list into original and cloned lists.
        Node* dummy = new Node(0);
        Node* copyCurr = dummy;
        curr = head;
        
        while (curr) {
            copyCurr->next = curr->next;
            curr->next = curr->next->next; // Restore original list
            
            copyCurr = copyCurr->next;
            curr = curr->next;
        }

        Node* clonedHead = dummy->next;
        delete dummy; // Clean up dummy node
        return clonedHead;
    }
};
