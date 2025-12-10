// Name: Sam Hajdukiewicz
// CS3500 Honors Project

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Global variable for current id - used for sorting
int curr_id = 0;

struct Production 
{
    string lhs;
    vector<string> rhs;
    int id = 9999999;
};

// Ascending order sorting by id value
bool ascSort(const Production& x, const Production& y) 
{ 
    return x.id < y.id; 
}

// Trimming a term from a string
string trim(const string &str) 
{
    // Getting terms
    size_t start = str.find_first_not_of(" ");
    size_t end = str.find_last_not_of(" ");

    // Return empty string if nothing left- substring term otherwise
    string term;
    if (start == string::npos)
        term = "";
    
    else
        term = str.substr(start, end - start + 1);

    return term;
}

// Splitting up the parts of the string
vector<string> split(const string &str, char endChar) 
{
    vector<string> parts;
    size_t start = 0;
    size_t end = str.find(endChar, start);

    // Looping until the end
    while (end != string::npos) 
    {
        string token = str.substr(start, end - start);
        parts.push_back(trim(token));
        start = end + 1;
        end = str.find(endChar, start);
    }

    // Add last token
    if (start <= str.size()) 
        parts.push_back(trim(str.substr(start)));
    
    return parts;
}


// Printing out the grammar
void printGrammar(vector<Production>& grammar) 
{
    for (auto p : grammar) 
    {
        cout << p.lhs << " -> ";
        // Looping through rhs terms
        for (size_t i = 0; i < p.rhs.size(); i++) 
        {
            cout << p.rhs[i];
            // Print out "|" if not last term
            if (i + 1 != p.rhs.size()) 
                cout << " | ";
        }
        cout << endl;
    }
}

// Reading the initial input grammar
vector<Production> readGrammar() 
{
    vector<Production> grammar;
    string line;

    cout << "Original grammar:\n";

    // Keep looping until reaching an empty line
    while (true) 
    {
        getline(cin, line);
        if (line.empty()) 
            break;

        // Looking for arrow
        size_t arrow = line.find("->");
        // Trimming out lhs from before arrow
        string lhs = trim(line.substr(0, arrow));
        // Trimming out rhs from after arrow
        string rhs = trim(line.substr(arrow + 2)); 

        // Splitting up rhs
        vector<string> rhsParts = split(rhs, '|');

        grammar.push_back({lhs, rhsParts});
    }
    return grammar;
}

// Direct Left Recursion
void eliminateDirectLeftRecursion(Production& p, vector<Production>& grammar) 
{
    // Return to not add ' to NTs in rhs that already have them (I was getting an odd issue)
    if (!p.lhs.empty() && p.lhs.back() == '\'')
        return;  

    vector<string> alphas;
    vector<string> betas;

    for (auto rhs: p.rhs) 
    {
        rhs = trim(rhs);
        // Check if first term of rhs part is same as lhs
        // If yes, add non-lhs part
        if (rhs.substr(0, p.lhs.size()) == p.lhs) 
            alphas.push_back(trim(rhs.substr(p.lhs.size()))); 

        else 
            betas.push_back(rhs);
    }

    if (alphas.empty()) 
        return;

    string newNT = p.lhs + "'";

    // Update original: S -> beta S'
    p.rhs.clear();
    for (auto b : betas) 
    {
        if (b == "empty")
            p.rhs.push_back(newNT);

        else
            p.rhs.push_back(b + " " + newNT);
    }

    // New rule: S' -> alpha S' | empty
    Production newP;
    newP.lhs = newNT;

    // Adding rhs parts
    for (auto a : alphas) 
        newP.rhs.push_back(a + " " + newNT);
    
    newP.rhs.push_back("empty");

    // Adding id for sorting
    newP.id = curr_id++;

    grammar.insert(grammar.begin() + 1, newP);

    sort(grammar.begin(), grammar.end(), ascSort);
}

// Indirect Left Recursion 
void eliminateIndirectLeftRecursion(vector<Production>& grammar) 
{
    for (size_t i = 0; i < grammar.size(); i++) 
    {
        // Updating id for sorting
        grammar[i].id = curr_id++;

        for (size_t j = 0; j < i; j++) 
        {
            vector<string> newRhs;

            for (auto rhs : grammar[i].rhs) 
            {
                rhs = trim(rhs);

                // Checking if first term of rhs is equal to lhs
                if (rhs.substr(0, grammar[j].lhs.size()) == grammar[j].lhs) 
                {
                    string lhsPart = rhs.substr(grammar[j].lhs.size());
                    // Part of rhs without lhs
                    string rhsPart = trim(lhsPart);

                    // Looping through terms of rhs
                    for (auto term : grammar[j].rhs) 
                    {
                        if (term == "empty") 
                        {
                            if (rhsPart.empty())
                                newRhs.push_back("empty");

                            else
                                newRhs.push_back(rhsPart);
                        }

                        else 
                        {
                            if (rhsPart.empty())
                                newRhs.push_back(trim(term));

                            else
                                newRhs.push_back(trim(term + " " + rhsPart));
                               
                        }
                    }
                } 
                else 
                    newRhs.push_back(rhs);   
            }
            grammar[i].rhs = newRhs;
        }
        eliminateDirectLeftRecursion(grammar[i], grammar);
    }
}

int main() {
    vector<Production> grammar = readGrammar();

    cout << "\nOriginal Grammar:\n";
    printGrammar(grammar);

    eliminateIndirectLeftRecursion(grammar);

    cout << "\nOutput:\n";
    printGrammar(grammar);

    return 0;
}
