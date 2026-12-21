//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Jacobsin Enriquez
// Date        : 12/13/26
// Description : ABCU course planner. Loads the Computer Science course file
//               into a binary search tree, prints every course in
//               alphanumeric order, and prints one course with its
//               prerequisites.
//============================================================================

#include <iostream>   // cout, cin
#include <fstream>    // ifstream, to read the course file
#include <sstream>    // stringstream, to split a line on commas
#include <string>
#include <vector>
#include <cctype>     // toupper

using namespace std;

// ---------------------------------------------------------------------------
// one Course holds the data from one line of the file
// ---------------------------------------------------------------------------
struct Course {
    string courseNumber;            // e.g. "CSCI200"
    string name;                    // e.g. "Data Structures"
    vector<string> prerequisites;   // course numbers; empty if none
};

// ---------------------------------------------------------------------------
// one node in the tree holds a whole Course and two links
// ---------------------------------------------------------------------------
struct Node {
    Course course;      // the whole course this node stores
    Node* left;         // smaller course numbers
    Node* right;        // larger course numbers

    // a new node starts with no children
    Node(Course aCourse) {
        course = aCourse;
        left = nullptr;
        right = nullptr;
    }
};

// ---------------------------------------------------------------------------
// the tree class - the parts room
//   Smaller course numbers are shelved down the left aisle, larger ones down
//   the right. main() only uses the public functions (the counter window);
//   anything that takes a Node* is private (staff only).
// ---------------------------------------------------------------------------
class BinarySearchTree {
private:
    Node* root;     // the front bin (nullptr = the room is empty)
    int count;      // how many courses are on the shelves

    void addNode(Node* node, Node* newNode);    // ADD_NODE
    void printInOrder(Node* node);              // PRINT_IN_ORDER
    void destroyNodes(Node* node);              // DESTROY_NODES
    int checkNodePrerequisites(Node* node);     // CHECK_PREREQUISITES

public:
    BinarySearchTree();
    ~BinarySearchTree();
    void insert(Course course);                 // INSERT_COURSE
    Course* findCourse(string courseNumber);    // FIND_COURSE
    void clear();                               // CLEAR_TREE
    void printCourseList();                     // PRINT_COURSE_LIST
    int checkPrerequisites();                   // CHECK_PREREQUISITES (starts at root)
    int size();
};

/**
 * Constructor: open a new parts room with no bins on the shelves
 */
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
    count = 0;
}

/**
 * Destructor: return every bin to the tool crib when the tree goes away
 */
BinarySearchTree::~BinarySearchTree() {
    clear();
}

/**
 * Put a new course on the shelves (INSERT_COURSE)
 *
 * @param course The course to store
 */
void BinarySearchTree::insert(Course course) {
    // Build a new bin for this course (both shelf spots start empty)
    Node* newNode = new Node(course);

    // CHECK: is the parts room empty? Then this bin becomes the front bin
    if (root == nullptr) {
        root = newNode;
    }
    else {
        // Otherwise find its shelf spot, starting at the front bin
        addNode(root, newNode);
    }

    count = count + 1;
}

/**
 * Walk the aisles until an empty shelf spot is found (ADD_NODE)
 *
 * @param node    The bin we are standing at
 * @param newNode The bin we are trying to shelve
 */
void BinarySearchTree::addNode(Node* node, Node* newNode) {
    // CHECK: is the new course number smaller? Then go down the left aisle
    if (newNode->course.courseNumber < node->course.courseNumber) {
        if (node->left == nullptr) {
            node->left = newNode;               // empty spot: shelve it here
        }
        else {
            addNode(node->left, newNode);       // taken: keep walking left
        }
    }
    else {
        // Larger (or equal) course number: go down the right aisle
        if (node->right == nullptr) {
            node->right = newNode;              // empty spot: shelve it here
        }
        else {
            addNode(node->right, newNode);      // taken: keep walking right
        }
    }
}

/**
 * Look up one course by number (FIND_COURSE)
 *
 * @param courseNumber The course number to find, e.g. "CSCI300"
 * @return A pointer to the course, or nullptr if we don't stock it
 */
Course* BinarySearchTree::findCourse(string courseNumber) {
    // Start at the front bin
    Node* current = root;

    // Walk the aisles until we find it or hit an empty shelf spot
    while (current != nullptr) {
        // CHECK: is this the course we want? Hand back the address of its tag
        if (current->course.courseNumber == courseNumber) {
            return &current->course;
        }

        // Smaller: go left. Larger: go right
        if (courseNumber < current->course.courseNumber) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    // Hit an empty shelf spot: the course is not in the tree
    return nullptr;
}

/**
 * Print every course in alphanumeric order (PRINT_COURSE_LIST)
 */
void BinarySearchTree::printCourseList() {
    cout << "Here is a sample schedule:" << endl;
    printInOrder(root);
}

/**
 * Inventory walk: left aisle, this bin, right aisle (PRINT_IN_ORDER)
 *
 * @param node The bin we are standing at
 */
void BinarySearchTree::printInOrder(Node* node) {
    // CHECK: stop at an empty shelf spot
    if (node != nullptr) {
        printInOrder(node->left);       // count the smaller-parts aisle first
        cout << node->course.courseNumber << ", " << node->course.name << endl;
        printInOrder(node->right);      // then the larger-parts aisle
    }
}

/**
 * Return every bin to the tool crib and reset the room (CLEAR_TREE)
 */
void BinarySearchTree::clear() {
    destroyNodes(root);
    root = nullptr;
    count = 0;
}

/**
 * Free the left aisle, the right aisle, then this bin (DESTROY_NODES)
 * Children first, root last, so no bin is ever stranded (MemoryDemo Test 2)
 *
 * @param node The bin we are standing at
 */
void BinarySearchTree::destroyNodes(Node* node) {
    // CHECK: stop at an empty shelf spot
    if (node != nullptr) {
        destroyNodes(node->left);
        destroyNodes(node->right);
        delete node;                    // return this bin to the tool crib
    }
}

/**
 * Check every course's prerequisites against what is on the shelves
 *
 * @return How many prerequisites were missing (0 = all good)
 */
int BinarySearchTree::checkPrerequisites() {
    return checkNodePrerequisites(root);
}

/**
 * Walk every bin and check each prerequisite tag exists (CHECK_PREREQUISITES)
 *
 * @param node The bin we are standing at
 * @return How many missing prerequisites were found in this part of the tree
 */
int BinarySearchTree::checkNodePrerequisites(Node* node) {
    // CHECK: an empty shelf spot has nothing to check
    if (node == nullptr) {
        return 0;
    }

    // Check the left aisle first
    int errors = checkNodePrerequisites(node->left);

    // Check this bin's prerequisite list against the shelves
    for (const string& prereq : node->course.prerequisites) {
        if (findCourse(prereq) == nullptr) {
            cout << node->course.courseNumber << ": prerequisite " << prereq
                 << " is not a course in the file" << endl;
            errors = errors + 1;
        }
    }

    // Then the right aisle
    errors = errors + checkNodePrerequisites(node->right);
    return errors;
}

/**
 * How many courses are on the shelves
 */
int BinarySearchTree::size() {
    return count;
}

// ---------------------------------------------------------------------------
// helper functions - the shop tools (TRIM, UPPERCASE, SPLIT)
// ---------------------------------------------------------------------------

/**
 * Wipe spaces, tabs, and hidden line-ending characters (\r, \n) off both ends
 *
 * @param text The text to clean, e.g. "  CSCI100\r"
 * @return The cleaned text, e.g. "CSCI100" (empty if nothing is left)
 */
string trim(const string& text) {
    const string junk = " \t\r\n";

    // Find the first and last characters that are NOT junk
    size_t start = text.find_first_not_of(junk);
    if (start == string::npos) {
        return "";                          // the whole thing was junk
    }
    size_t end = text.find_last_not_of(junk);

    // Keep only the part in between
    return text.substr(start, end - start + 1);
}

/**
 * Make every letter capital so "csci400" matches "CSCI400"
 *
 * @param text The text to convert
 * @return The same text in all capital letters
 */
string toUpperCase(string text) {
    for (char& letter : text) {
        letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    }
    return text;
}

/**
 * Cut one line of the file into pieces at each comma, and trim each piece
 *   [0] = course number, [1] = name, [2] and after = prerequisites
 * Empty pieces are kept here; loadCourses checks for and skips them
 *
 * @param line One line from the course file
 * @return The pieces of the line, in order
 */
vector<string> splitLine(const string& line) {
    vector<string> tokens;
    stringstream lineStream(line);
    string token;

    // Read up to each comma, one piece at a time
    while (getline(lineStream, token, ',')) {
        tokens.push_back(trim(token));
    }
    return tokens;
}

// ---------------------------------------------------------------------------
// loading the course file - receiving the shipment
// ---------------------------------------------------------------------------

/**
 * Build one course tag from the pieces of one line (CREATE_COURSE)
 *   [0] = course number, [1] = name, [2] and after = prerequisites
 *
 * @param tokens The trimmed pieces of one line
 * @return A filled-in Course
 */
Course createCourse(const vector<string>& tokens) {
    Course course;
    course.courseNumber = toUpperCase(tokens[0]);
    course.name = tokens[1];

    // Everything after the name is a prerequisite; skip empty pieces
    for (size_t i = 2; i < tokens.size(); i++) {
        if (!tokens[i].empty()) {
            course.prerequisites.push_back(toUpperCase(tokens[i]));
        }
    }
    return course;
}

/**
 * Open the course file, check its format, and load the tree (LOAD_COURSES)
 * All or nothing: if any line or prerequisite is bad, the tree is emptied
 *
 * @param fileName The file to open, e.g. "CS 300 ABCU_Advising_Program_Input.csv"
 * @param tree     The tree to load the courses into
 * @return true if every course loaded, false if the file had problems
 */
bool loadCourses(const string& fileName, BinarySearchTree& tree) {
    // Start with empty shelves so loading twice doesn't double the courses
    tree.clear();
    int errorCount = 0;
    int lineNumber = 0;

    // CHECK: can we open the file?
    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "Error: cannot open file " << fileName << endl;
        return false;
    }

    // First pass: read every line, check its format, and shelve the course
    string line;
    while (getline(file, line)) {
        lineNumber = lineNumber + 1;
        line = trim(line);

        // Skip blank lines
        if (line.empty()) {
            continue;
        }

        // CHECK: every line needs at least a course number and a name
        vector<string> tokens = splitLine(line);
        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
            cout << "Line " << lineNumber
                 << ": a course needs a course number and a name" << endl;
            errorCount = errorCount + 1;
            continue;
        }

        tree.insert(createCourse(tokens));
    }
    file.close();

    // Second pass: every prerequisite must be a course that was in the file
    errorCount = errorCount + tree.checkPrerequisites();

    // All or nothing: reject the whole shipment if anything was wrong
    if (errorCount > 0) {
        cout << errorCount << " error(s) found. No course data was loaded." << endl;
        tree.clear();
        return false;
    }

    cout << tree.size() << " courses loaded." << endl;
    return true;
}

// ---------------------------------------------------------------------------
// print one course - looking up a part at the counter
// ---------------------------------------------------------------------------

/**
 * Print one course with its prerequisites and their names (SEARCH_COURSE)
 *
 * @param tree         The loaded tree
 * @param courseNumber What the advisor typed, e.g. " csci400 "
 */
void printCourse(BinarySearchTree& tree, string courseNumber) {
    // Clean up what was typed so " csci400 " matches "CSCI400"
    courseNumber = toUpperCase(trim(courseNumber));

    // Look it up on the shelves
    Course* course = tree.findCourse(courseNumber);

    // CHECK: not stocked? Say so and stop
    if (course == nullptr) {
        cout << "Course " << courseNumber << " was not found." << endl;
        return;
    }

    // Read the tag: number and name
    cout << course->courseNumber << ", " << course->name << endl;

    // CHECK: no prerequisites?
    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    // The tag only lists prerequisite numbers, so look up each one for its name
    cout << "Prerequisites:" << endl;
    for (const string& prereqNumber : course->prerequisites) {
        Course* prereq = tree.findCourse(prereqNumber);
        if (prereq != nullptr) {
            cout << "    " << prereqNumber << ", " << prereq->name << endl;
        }
        else {
            // Can't happen after a good load (validation checked every one)
            cout << "    " << prereqNumber << endl;
        }
    }
}


// ---------------------------------------------------------------------------
// main: the menu - the counter window advisors use (MAIN_MENU)
// ---------------------------------------------------------------------------

/**
 * Show the menu and handle each choice until the advisor picks 9
 */
int main() {
    BinarySearchTree tree;      // the parts room, empty until Option 1
    bool loaded = false;        // has a course file been loaded yet?
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        cout << endl;
        cout << "  1. Load Data Structure." << endl;
        cout << "  2. Print Course List." << endl;
        cout << "  3. Print Course." << endl;
        cout << "  9. Exit" << endl;
        cout << endl;
        cout << "What would you like to do? ";

        // Read the WHOLE line as text so typing "abc" can't jam cin
        string input;
        if (!getline(cin, input)) {
            break;                                  // input ended: exit cleanly
        }
        input = trim(input);

        // Try to turn the text into a number; anything else is not valid
        try {
            size_t used = 0;
            choice = stoi(input, &used);
            if (used != input.size()) {
                choice = -1;                        // e.g. "2abc"
            }
        }
        catch (...) {
            choice = -1;                            // e.g. "abc" or empty
        }

        if (choice == 1) {
            // Option 1: ask for the file name, then receive the shipment
            cout << "Enter the course file name: ";
            string fileName;
            getline(cin, fileName);
            loaded = loadCourses(trim(fileName), tree);
        }
        else if (choice == 2 || choice == 3) {
            // CHECK: nothing on the shelves yet? Tell them what to do
            if (!loaded) {
                cout << "Please load the course data first (Option 1)." << endl;
            }
            else if (choice == 2) {
                // Option 2: every course in alphanumeric order
                tree.printCourseList();
            }
            else {
                // Option 3: one course and its prerequisites
                cout << "What course do you want to know about? ";
                string courseNumber;
                getline(cin, courseNumber);
                printCourse(tree, courseNumber);
            }
        }
        else if (choice != 9) {
            cout << input << " is not a valid option." << endl;
        }
    }

    cout << "Thank you for using the course planner!" << endl;
    return 0;
}
