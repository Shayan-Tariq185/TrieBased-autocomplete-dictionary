
#include <iostream>
#include <string>
#include <fstream>

using namespace std;

template <typename T>
class Vector
{
private:
    T* data;           
    int capacity;      
    int size;          

public:
    Vector() 
    {
        capacity = 10;
        size = 0;
        data = new T[capacity];
    }

    ~Vector() 
    {
        delete[] data;
    }

    Vector(const Vector& other) 
    {
        capacity = other.capacity;
        size = other.size;
        data = new T[capacity];
        for (int i = 0; i < size; i++) 
        {
            data[i] = other.data[i];
        }
    }

    Vector& operator=(const Vector& other) 
    {
        if (this != &other)
        {
            delete[] data;
            capacity = other.capacity;
            size = other.size;
            data = new T[capacity];
            for (int i = 0; i < size; i++) 
            {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    T& operator[](int index) 
    {
        return data[index];
    }

    void pushBack(const T& value) 
    {
        if (size >= capacity) 
        {
            capacity = capacity * 2;
            T* newData = new T[capacity];
            for (int i = 0; i < size; i++) 
            {
                newData[i] = data[i];
            }
            delete[] data;
            data = newData;
        }
        data[size] = value;
        size++;
    }

    int getSize() 
    {
        return size;
    }

    bool isEmpty()
    {
        if (size == 0)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    
    void clear()
	{
    	size = 0;
	}

};

struct TrieNode 
{
    char character;                
    Vector<TrieNode*> children;          
    bool isComplete;                     
    string meaning;                     
    Vector<string> synonyms;            

    TrieNode(char c = '\0') 
    {
        character = c;
        isComplete = false;
        meaning = "";
    }
};


class Trie 
{
private:
    TrieNode* root;

    TrieNode* findChild(TrieNode* node, char c) 
    {
        for (int i = 0; i < node->children.getSize(); i++) 
        {
            if (node->children[i]->character == c) {

                return node->children[i];
            }
        }
        return nullptr;
    }

    string convertToLowerCase(string str) 
    {
        string result = str;
        for (int i = 0; i < result.length(); i++) 
        {
            if (result[i] >= 'A' && result[i] <= 'Z') 
            {

                result[i] = result[i] + 32;
            }
        }
        return result;
    }

    void collectAllWords(TrieNode* node, string prefix, Vector<string>& words) 
    {
        if (node == nullptr) 
        {
            return;
        }
        
        if (node->isComplete != false) 
        {
            words.pushBack(prefix);
        }
        
        for (int i = 0; i < node->children.getSize(); i++) 
        {
            collectAllWords(node->children[i], prefix + node->children[i]->character, words);
        }
    }

    void sortStrings(Vector<string>& words, bool ascending) 
    {
        for (int i = 0; i < words.getSize() - 1; i++) 
        {
            for (int j = 0; j < words.getSize() - i - 1; j++) 
            {
                bool shouldSwap = ascending ? (words[j] > words[j + 1]) : (words[j] < words[j + 1]);
                
                if (shouldSwap != false) 
                {
                    string temp = words[j];
                    words[j] = words[j + 1];
                    words[j + 1] = temp;
                }
            }
        }
    }

    string sortString(string str) 
    {
        for (int i = 0; i < str.length() - 1; i++) 
        {
            for (int j = 0; j < str.length() - i - 1; j++) 
            {
                if (str[j] > str[j + 1]) 
                {
                    char temp = str[j];
                    str[j] = str[j + 1];
                    str[j + 1] = temp;
                }
            }
        }
        return str;
    }

public:
    Trie() 
    {
        root = new TrieNode();
    }

    void insertWord(string word, string meaning, Vector<string> synonyms) 
    {
        word = convertToLowerCase(word);
        TrieNode* current = root;
        
        for (int i = 0; i < word.length(); i++) 
        {
            char c = word[i];
            TrieNode* child = findChild(current, c);
            
            if (child == nullptr) 
            {
                child = new TrieNode(c);
                current->children.pushBack(child);
            }
            current = child;
        }
        
        current->isComplete = true;
        current->meaning = meaning;
        current->synonyms = synonyms;
    }

    void createDictionary(string fName)
    {
        ifstream file(fName);
        
        if (!file.is_open()) 
        {
            cout << "Sorry. Could not open the file " << fName << endl;
            return;
        }
        
        string line;
        string currentWord = "";
        string currentMeaning = "";
        Vector<string> currentSynonyms;
        
        while (getline(file, line)) 
        {
            if (line.empty()) 
            {
                continue;
            }
            
            if (line[0] == '-' && line.length() > 1 && line[1] != '-')
            {
                if (!currentWord.empty()) 
                {
                    insertWord(currentWord, currentMeaning, currentSynonyms);
                }
                currentWord = line.substr(1);
                currentMeaning = "";
                currentSynonyms.clear();
                
            } 
            
            else if (line[0] == '-' && line.length() > 1 && line[1] == '-') 
            {
                currentMeaning = line.substr(2);
                
            } 
            
            else if (line[0] != '-') 
            {
                currentSynonyms.pushBack(line);
            }
        }
        
        if (!currentWord.empty()) 
        {
            insertWord(currentWord, currentMeaning, currentSynonyms);
        }
        
        file.close();
        cout << "Dictionary has been created successfully from " << fName << endl;
    }

    Vector<string> displayAscending() 
    {

        Vector<string> words;
        collectAllWords(root, "", words);
        sortStrings(words, true);
        return words;
    }

    Vector<string> displayDescending() 
    {
        Vector<string> words;
        collectAllWords(root, "", words);
        sortStrings(words, false);
        return words;
    }

    bool FindWord(string search) 
    {
        search = convertToLowerCase(search);
        TrieNode* current = root;
        
        for (int i = 0; i < search.length(); i++) 
        {
            TrieNode* child = findChild(current, search[i]);
            if (child == nullptr) 
            {
                return false;
            }
            current = child;
        }
        
        return current->isComplete;
    }

    Vector<string> findSynonyms(string search) 
    {
        search = convertToLowerCase(search);
        TrieNode* current = root;
        
        for (int i = 0; i < search.length(); i++) 
        {
            TrieNode* child = findChild(current, search[i]);
            if (child == nullptr) 
            {
                Vector<string> empty;
                return empty;
            }
            current = child;
        }
        
        if (current->isComplete) 
        {
            return current->synonyms;
        }
        
        Vector<string> empty;
        return empty;
    }

    string FindMeaning(string search) 
    {
        search = convertToLowerCase(search);
        TrieNode* current = root;
        
        for (int i = 0; i < search.length(); i++) 
        {
            TrieNode* child = findChild(current, search[i]);
            if (child == nullptr) 
            {
                return "";
            }
            current = child;
        }
        
        if (current->isComplete) 
        {
            return current->meaning;
        }
        
        return "";
    }

    Vector<string> displaySmaller(int length) 
    {
        Vector<string> allWords;
        collectAllWords(root, "", allWords);
        
        Vector<string> result;
        for (int i = 0; i < allWords.getSize(); i++) 
        {
            if (allWords[i].length() < length) 
            {
                result.pushBack(allWords[i]);
            }
        }
        
        sortStrings(result, true);
        return result;
    }

    Vector<string> displaySE(int length) 
    {
        Vector<string> allWords;
        collectAllWords(root, "", allWords);
        
        Vector<string> result;
        for (int i = 0; i < allWords.getSize(); i++) 
        {
            if (allWords[i].length() <= length) 
            {
                result.pushBack(allWords[i]);
            }
        }
        
        sortStrings(result, true);
        return result;
    }

    Vector<string> displayGreater(int length) 
    {
        Vector<string> allWords;
        collectAllWords(root, "", allWords);
        
        Vector<string> result;
        for (int i = 0; i < allWords.getSize(); i++) 
        {
            if (allWords[i].length() > length) 
            {
                result.pushBack(allWords[i]);
            }
        }
        
        sortStrings(result, true);
        return result;
    }

    Vector<string> displayAnagrams(string key) 
    {
        key = convertToLowerCase(key);
        string sortedKey = sortString(key);
        
        Vector<string> allWords;
        collectAllWords(root, "", allWords);
        
        Vector<string> result;
        for (int i = 0; i < allWords.getSize(); i++) 
        {
            string sortedWord = sortString(allWords[i]);
            if (sortedWord == sortedKey && allWords[i] != key) 
            {
                result.pushBack(allWords[i]);
            }
        }
        
        sortStrings(result, true);
        return result;
    }

    Vector<string> completeString(string eword) 
    {
        eword = convertToLowerCase(eword);
        TrieNode* current = root;
        
        for (int i = 0; i < eword.length(); i++) 
        {
            TrieNode* child = findChild(current, eword[i]);
            if (child == nullptr)
            {
                Vector<string> empty;
                return empty;
            }
            current = child;
        }
        
        Vector<string> result;
        collectAllWords(current, eword, result);
        sortStrings(result, true);
        return result;
    }
};

void mainMenu() 
{
    cout << "\nDictionary Management System" << endl;
    cout << "1.  Display the words in ascending order" << endl;
    cout << "2.  Display the words in descending order" << endl;
    cout << "3.  Find a word" << endl;
    cout << "4.  Find synonyms of a word" << endl;
    cout << "5.  Find meaning of a word" << endl;
    cout << "6.  Display the words smaller than given length" << endl;
    cout << "7.  Display the words equal or smaller than given length" << endl;
    cout << "8.  Display the words greater than given length" << endl;
    cout << "9.  Find anagrams of a word" << endl;
    cout << "10. Complete a word (Bonus)" << endl;
    cout << "11. Exit" << endl;
    cout << "Enter your choice: ";
}

int main() 
{
    Trie dictionary;
    string filename = "dictionary1.txt";
    dictionary.createDictionary(filename);
    
    int choice;
    
    do 
    {
        mainMenu();
        cin >> choice;
        while (choice < 1 || choice > 11)
        {
            cout << "Enter the correct choice: ";
            cin >> choice;
        }
        
        switch (choice) 
        {
            case 1: 
            {
                cout << "Words in Ascending Order:" << endl;
                Vector<string> words = dictionary.displayAscending();
                if (words.isEmpty()) 
                {
                    cout << "Dictionary is empty" << endl;
                } 
                else 
                {
                    for (int i = 0; i < words.getSize(); i++) 
                    {
                        cout << (i + 1) << ". " << words[i] << endl;
                    }
                    cout << "\nTotal words: " << words.getSize() << endl;
                }
                break;
            }
            
            case 2: 
            {
                cout << "Words in Descending Order:" << endl;
                Vector<string> words = dictionary.displayDescending();
                if (words.isEmpty()) 
                {
                    cout << "Dictionary is empty" << endl;
                } 
                else 
                {
                    for (int i = 0; i < words.getSize(); i++) 
                    {
                        cout << (i + 1) << ". " << words[i] << endl;
                    }
                    cout << "\nTotal words: " << words.getSize() << endl;
                }
                break;
            }
            
            case 3: 
            {
                string word;
                cout << "Enter the word to search: ";
                getline(cin >> ws, word);
                
                bool found = dictionary.FindWord(word);
                if (found) 
                {
                    cout << "Word '" << word << "' has been found in dictionary." << endl;
                }
                else 
                {
                    cout << "Word '" << word << "' has not been found in dictionary." << endl;
                }
                break;
            }
            
            case 4: 
            {
                string word;
                cout << "Enter the word to find synonyms: ";
                getline(cin >> ws, word);
                
                Vector<string> synonyms = dictionary.findSynonyms(word);
                if (synonyms.isEmpty()) 
                {
                    cout << "No synonyms found for '" << word << "'" << endl;
                } 
                else 
                {
                    cout << "Synonyms of '" << word << "':" << endl;
                    for (int i = 0; i < synonyms.getSize(); i++) 
                    {
                        cout << "* " << synonyms[i] << endl;
                    }
                }
                break;
            }
            
            case 5: 
            {
                string word;
                cout << "Enter the word to find meaning: ";
                getline(cin >> ws, word);
                
                string meaning = dictionary.FindMeaning(word);
                if (meaning.empty()) 
                {
                    cout << "No meaning found for '" << word << "'" << endl;
                } 
                else 
                {
                    cout << "Meaning of '" << word << "':" << endl;
                    cout << meaning << endl;
                }
                break;
            }
            
            case 6: 
            {
                int length;
                cout << "Enter length: ";
                cin >> length;
            
                Vector<string> words = dictionary.displaySmaller(length);
                cout << "\nWords smaller than length " << length << ":" << endl;
                if (words.isEmpty()) 
                {
                    cout << "No words have been found." << endl;
                } 
                
                else 
                {
                    for (int i = 0; i < words.getSize(); i++) 
                    {
                        cout << (i + 1) << ". " << words[i] << " (length: " << words[i].length() << ")" << endl;
                    }
                    cout << "\nTotal words: " << words.getSize() << endl;
                }
                break;
            }
            
            case 7: 
            {
                int length;
                cout << "Enter length: ";
                cin >> length;
                
                Vector<string> words = dictionary.displaySE(length);
                cout << "\nWords equal or smaller than length " << length << ":" << endl;
                if (words.isEmpty()) 
                {
                    cout << "No words have been found" << endl;
                } 
                else 
                {
                    for (int i = 0; i < words.getSize(); i++) 
                    {
                        cout << (i + 1) << ". " << words[i] << " (length: " << words[i].length() << ")" << endl;
                    }
                    cout << "\nTotal words: " << words.getSize() << endl;
                }
                break;
            }
            
            case 8: 
            {
                int length;
                cout << "Enter length: ";
                cin >> length;
                
                Vector<string> words = dictionary.displayGreater(length);
                cout << "\nWords greater than length " << length << ":" << endl;
                if (words.isEmpty()) 
                {
                    cout << "No words have been found" << endl;
                } 
                else 
                {
                    for (int i = 0; i < words.getSize(); i++) 
                    {
                        cout << (i + 1) << ". " << words[i] << " (length: " << words[i].length() << ")" << endl;
                    }
                    cout << "\nTotal words: " << words.getSize() << endl;
                }
                break;
            }
            
            case 9: 
            {
                string word;
                cout << "Enter the word to find anagrams for: ";
                getline(cin >> ws, word);
                
                Vector<string> anagrams = dictionary.displayAnagrams(word);
                cout << "\nAnagrams of '" << word << "':" << endl;
                if (anagrams.isEmpty()) 
                {
                    cout << "No anagrams have been found" << endl;
                } 
                else 
                {
                    for (int i = 0; i < anagrams.getSize(); i++) 
                    {
                        cout << (i + 1) << ". " << anagrams[i] << endl;
                    }
                    cout << "\nTotal anagrams: " << anagrams.getSize() << endl;
                }
                break;
            }
            
            case 10: 
            {
                string prefix;
                cout << "Enter the partial word to complete: ";
                getline(cin >> ws, prefix);
                
                Vector<string> completions = dictionary.completeString(prefix);
                cout << "\nPossible completions for '" << prefix << "':" << endl;
                if (completions.isEmpty()) 
                {
                    cout << "No completions have been found" << endl;
                } 
                else 
                {
                    for (int i = 0; i < completions.getSize(); i++) 
                    {
                        cout << (i + 1) << ". " << completions[i] << endl;
                    }
                    cout << "\nTotal completions: " << completions.getSize() << endl;
                }
                break;
            }
            
            case 11: 
            {
                cout << "Exiting the Program" << endl;
                break;
            }
        }
    } while (choice != 11);
}
