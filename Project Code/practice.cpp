
// Contains Duplicate II

bool containsNearbyDuplicate(vector<int>& nums, int k) {
    unordered_map<int, int> mp; // nums[i], i
    
    int n = nums.size();

    for(int i=0; i<n; i++) {
        if(mp.find(nums[i]) != mp.end() &&
            abs(mp[nums[i]] - i) <= k) {
                return true;
            }
        else{
            mp[nums[i]] = i; // {num, index}
        }
    }
    return false;

}

// Valid Anagrams
// Approach 1:
bool isAnagram(string s, string t) {

    sort(begin(s), end(s));
    sort(begin(t), end(t));

    return s == t;
}

// Approach 2:
bool isAnagram(string s, string t) {

    vector<int> count(26,0);

    for(char &ch : s){
        count[ch-'a']++;
    }
    
    for(char &ch : t){
        count[ch-'a']--;
    }

    for(int i=0; i<count.size();i++) {
        if(count[i] == 1){
            return false;
        }
    }

    return true;
}


// Two Sum
vector<int> twoSum(vector<int>& nums, int target) {
    int n = nums.size();

    unordered_map<int, int> mp; // nums[i], i
    

    for(int i = 0; i < n; i++) {
        int remaining = target - nums[i];
        
        if(mp.find(remaining) != mp.end()) {
            return {mp[remaining] , i}
        }

        mp[nums[i]] = i;
    }

    return {};
}

// Two Sum II - Input Array is sorted  (Medium)

vector<int> twoSum(vector<int>& numbers, int target) {
    int n = numbers.size();
    int i = 0;
    int j = n-1;

    while(i < j) {
        if(numbers[i] + numbers[j] > target) {
            j--;
        }
        else if(numbers[i] + numbers[j] < target) {
            i++;
        }
        else{
            return {i+1, j+1}; // One base indexing
        }
    }

    return {};
}

// Group Anagrams
// Approach 1:
vector<vector<string>> groupAnagrams(vector<string>& strs) {
    int n = strs.size();

    unordered_map<string, vector<string>> mp;

    vector<vector<string>> result;

    for(int i = 0; i < n; i++) {
        string temp = strs[i];

        sort(begin(temp), end(temp));
        mp[temp].push_back(strs[i]);
    }

    for(auto it : mp) {
        result.push_back(it.second);
    }

    return result;
}


// Container with most water

int maxArea(vector<int>& height) {
     int n = height.size();

     int i = 0;
     int j = n-1;

     int maxWater = 0

     while(i < j) {
        int h = max(height[i], height[j]);
        int w  = j-i;
        maxWater = max(maxWater, w * h);

        if(height[i] < height[j]){
            i++;
        }
        else{
            j--;
        }
    }

    return maxWater;
}


// Trapping Rain Water
vector<int> getLeftMaxArray(vector<int>& height, int& n) {

    vector<int> leftMax(n);

    leftMax[0] = height[0];

    for(int i=1; i<n; i++) {
        leftMax[i] = max(height[i], leftMax[i-1]);
    }

    return leftMax;
}

vector<int> getRightMaxArray(vector<int>& height, int& n) {

    vector<int> rightMax(n);

    rightMax[n-1] = height[n-1];

    for(int i=n-2; i>=0; i--) {
        rightMax[i] = max(height[i], rightMax[i+1]);
    }

    return rightMax;
}

int trap(vector<int>& height){
    int n = height.size();

    vector<int> leftMax = getLeftMaxArray(height, n);
    vector<int> rightMax = getRightMaxArray(height, n);

    int sum = 0;
    for(int i = 0; i < n; i++) {
        int width = 1;
        int h = min(leftMax[i], rightMax[i]) - height[i];

        sum += (width*h);
    }
    
        return sum;
    
}

// Daily temperatures (Next Greater Element)
// Using Stack
vector<int> dailyTemperatures(vector<int>& temp) {
    int n = temp.size();
    stack<int> st;

    vector<int> result(n);

    for(int i = n-1; i>=0; i--) {
        while(!st.empty() && temp[i] >= temp[st.top()]) {
            st.pop();
        }

        if(st.empty()) {
            result[i] = 0;
        }
        else{
            result[i] = st.top() - i;
        }
        st.push(i);
    }

    return result;
}

// Daily Temperatures
// Brute Force Method

vector<int> dailyTemperatures(vector<int>& temperatures) {
    int n = temperatures.size();

    vector<int> result(n,0);

    for(int i=0; i<n-1; i++){
        for(int j=i+1; j<n; j++) {
            if (temperatures[j] > temperatures[i]){
                result[i] = j-i;
                break;
            }
        }
    }

    return result;
}

// Valid Paranthesis
bool isValid(string s) {
    stack<char> st;

    for(char &ch : s) {
        if(ch == '(' || ch == '{' || ch == '[') {
            st.push(ch);
            continue;
        }
        
        if(ch == ')') {
            if(st.top() == '(') {
                st.pop();
            }
            else{
                return false;
            }
        }
        else if(ch == '}') {
            if(st.top() == '{') {
                st.pop();
            }
            else{
                return false;
            }
        }
        else if(ch == ']') {
            if(st.top() == '[') {
                st.pop();
            }
            else{
                return false;
            }
        }
    }
    return st.empty();
}


// Evaluate Reverse Polish Notation
int Operate(int a, int b, string &token) {
    if(token == "+") {
        return a+b;
    }
    else if(token == "-") {
        return a-b;
    }
    if(token == "*") {
        return (long)a + (long)b;
    }
    if(token == "/") {
        return a/b;
    }
    return -1;
}

int evalRPN(vector<string>& tokens) {
    stack<int> st;

    int n = tokens.size();

    for(string &token : tokens) {
        if(token == "+" || token == "-" || token == "*" || token == "/") {
            int b = st.top();
            st.pop();
            int a = st.top();
            st.pop();

            int result = Operate(a,b,token);
            st.push(result);
        }
        else {
            st.push(stoi(token));
        }
    }

    return st.top(); 
}

// Binary Search
// Iterative
int search(vector<int>& nums, int target) {
    int n = nums.size();
    int l = 0;
    int r = n - 1;


    while(l <= r) {
        int mid = l + (r-l)/2;

        if(nums[mid] == target) {
            return mid;
        }
        else if(nums[mid] < target) {
            l = mid+1;
        }
        else if(nums[mid] > target) {
            r = mid - 1;
        }
    }

    return -1;
}

// Recursive
int solve(vector<int>& nums, int l, int r, int target) {
    if(l > r) {
        return -1;
    }

    int mid = l + (r-l)/2;

    if(nums[mid] == target) {
        return mid;
    }
    else if(nums[mid] < target) {
        return solve(nums, mid+1, r, target);
    }
    else if(nums[mid] > target) {
        return solve(nums, l, mid-1, target);
    }

}

int search(vector<int>& nums, int target) {
    int n = nums.size();

    return solve(nums, 0, n-1, target);
}

// Search a 2D Matrix:

bool searchMatrix(vector<vector<int>>& matrix, int target) {
    int m = matrix.size();
    int n = matrix[0].size();

    int i = 0, j=n-1;

    while(i < m && j >= 0) {
    
        if(matrix[i][j] == target) {
            return true;
        }
        else if(matrix[i][j] < target) {
            i++;
        }
        else if(matrix[i][j] > target) {
            j--;
        }
    }
    return false;
}

// Search a 2D Matrix: Using Binary Search
bool searchMatrix(vector<vector<int>>& matrix, int target) {
    int m = matrix.size();
    int n = matrix[0].size();

   int start = 0;
   int end = m*n - 1;

   while(start <= end) {
    int mid = start + (end-start)/2;
    
    int row = mid/n;
    int col = mid%n;

    if(matrix[row][col] == target) {
        return true;
    }
    else if(matrix[row][col] < target) {
        start = mid + 1;
    }
    else{
        end = mid - 1;
    }
   }

   return false;
}

// Find Minimum in Rotated Sorted Array
// Binary Search

int findMin(vector<int>& nums) {
    int n = nums.size();

    int l = 0;
    int r = n - 1;

    while(l < r) {
        int mid = l + (r-l)/2;

        if(nums[mid] > nums[r]) {
            l = mid+1;
        }
        else {
            r = mid;
        }
    }

    return arr[r];
}

// Search in rotated sorted array
// Step 1: Find the minimum in rotated sorted array
// Step 2: Use this element as the pivot and split the array into two halfs and apply binary search separately

int findPivot(vector<int>& nums, int n) {
    int l = 0;
    int r = n-1;

    while(l < r) {
        int mid = l + (r-l)/2;

        if(nums[mid] > nums[r]) {
            l = mid+1;
        }
        else{
            r = mid;
        }
    }
    return r;
}

int binarySearch(int l, int r, vector<int>& nums, int target) {
    while(l <= r) {
        int mid = l + (r-l)/2;
        if(nums[mid] < target) {
            r = mid-1;
        }
        else if(nums[mid] > target) {
            l = mid+1;
        }
        else{
            return mid;
        }
    }
    return -1;
}

int search(vector<int>& nums, int target) {
     
    int n = nums.size();

    int pivot_index = findPivot(nums, n);

    int idx = binarySearch(0, pivot_index-1, nums, target); // left side of pivot index

    if(idx != -1) {
        return idx;
    }
    
    int idx = binarySearch(0, pivot_index, n-1, nums, target); // right side including pivot index
    
    return idx;

}

// Reverse a Linked List

ListNode* reverseList(ListNode* head) {
    if(head == NULL || head->next == NULL) {
        return head;
    }

    ListNode* last = reverseList(head->next);
    head->next->next = head;
    head->next = NULL;


    return last;
}

// Merge Two Sorted Lists
ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
    

    if(list1 == NULL) {
        return list2;
    }

    if(list2 == NULL) {
        return list1;
    }

    ListNode* result;

    if(list1->val < list2->val) {
        result = list1;
        result->next = mergeTwoLists(list1->next, list2);
    }
    else {
        result = list2;
        result->next = mergeTwoLists(list1, list2->next);
    }

    return result;
}

// Merge Two Sorted Lists in Reverse Order

// Reverse List II

ListNode* reverseBetween(ListNode* head, int left, int right) {
    if(head == NULL || head->next == NULL) {
        return head;
    }

    ListNode* dummy = new ListNode(0);
    dummy->next = head;

    ListNode* prev = dummy;

    for(int i = 1; i < left; i++) {
        prev = prev->next;
    }

    ListNode* curr = prev->next;

    for(int i = 1; i < right-left; i++) {
        ListNode* temp = prev->next;
        prev->next = curr->next;
        curr->next = curr->next->next;
        prev->next->next = temp;
    }


    return dummy->next;

}

// Linked List Cycle II

ListNode* detectCycle(ListNode *head) {
    if(head == NULL || head->next == NULL) {
        return NULL;
    }

    ListNode* slow = head;
    ListNode* fast = head;

    while(fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;

        if(slow == fast) {
            break;
        }
    }

    if(slow != fast) {
        return NULL;
    }

    ListNode* pointer = head;

    while(slow != pointer) {
        slow = slow->next;
        pointer = pointer->next;
    }

    return pointer;
}

