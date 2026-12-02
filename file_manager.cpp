#include <bits/stdc++.h>
using namespace std;

namespace fs = filesystem;


const string YELLOW = "\033[33m";  //path
const string TURQUOISE = "\033[38;5;45m"; //create folder
const string GREEN = "\033[32m";    // files
const string BLUE =   "\033[34m";   // input
const string SKYBLUE = "\033[36m";  // folders
const string RED    = "\033[31m"; // Fail
const string RESET = "\033[0m";     // reset color

void createItem();
void deleteItem();
void openfile();
void renameItem();
void navigate();
void searchItem();

void createItem(fs::path currentPath, string name){

    fs::path fullPath = currentPath / name;
    if (fs::path(name).has_extension()){ //checks if it has extension like .txt , .cpp

        ofstream file(fullPath);
        file.close();
        cout << "File Created : " << name << endl;
        cout << endl;

    }else{

        if (fs::create_directories(fullPath)){ 

            cout << TURQUOISE << "Folder created : " << name << RESET << endl;

        }else{

            cout << RED << "Failed to create Folder!" << RESET << endl;

        }

    }

}

void deleteItem(fs::path currentPath, string name){

    fs::path fullpath = currentPath / name;
    if (!fs::exists(fullpath)){

        cout << RED << "Item Not Found" << RESET << endl;
        cout << endl;
        return;

    }else if (fs::is_regular_file(fullpath)){

        fs::remove(fullpath);
        cout << "File Removed " << endl;
        cout << endl;
        return;

    }else if (fs::is_directory(fullpath)){

        if (fs::is_empty(fullpath)){

            fs::remove(fullpath);
            cout << "Folder Deleted" << endl;
            cout << endl;
            return;

        }else{

            char s;
            cout << "Folder is not empty ... Do you still want to Proceed? y/n" << endl;
            cout << endl;
            cin.get(s);

            if (s == 'y'){

                fs::remove_all(fullpath);
                cout << "Folder Deleted" << endl;
                cout << endl;
                return;

            }else if (s == 'n') {

                return;

            }else{

                cout << RED << "Invalid Output" << RESET << endl;
                cout << endl;
                return;

            }

        }

    }

};

void openfile(fs::path &currentPath, string name){

    fs::path fullPath = currentPath / name;

    if (!fs::exists(fullPath)){

        cout << RED << "Can't Proceed!" << RESET << endl;
        cout << endl;
        return;

    }
    if (fs::is_directory(fullPath)){

        currentPath = fs::canonical(fullPath);
        return;

    }
    string command = "start \"\" \"" + fullPath.string() + "\""; //file opens in default apps;
    system(command.c_str());

    

}

void renameItem(fs::path currentPath, string oldName, string newName){

    fs::path oldPath = currentPath / oldName;
    fs::path newPath = currentPath / newName;

    if (!fs::exists(oldPath)){

        cout << RED << "Item Not Found" << RESET << endl;
        return;

    }

    if (fs::exists(newPath)){

        cout << RED << "Name already Exist" << RESET << endl;
        return;

    }

    try{

        fs::rename(oldPath, newPath);
        cout << "Rename Succesfully!" << endl;

    }catch(...){

        cout << RED << "Rename Failed" << RESET << endl;

    }

}

void searchItem(fs::path currentPath, string target){

    vector<fs::path> results;

    // convert target to lowercase
    string targetLower = target;
    transform(targetLower.begin(), targetLower.end(), targetLower.begin(), ::tolower);

    cout << "Searching...\n\n";

    for (auto it = fs::recursive_directory_iterator(currentPath, fs::directory_options::skip_permission_denied); it != fs::recursive_directory_iterator(); ++it){

        auto entry = *it;

        string name = entry.path().filename().string();

        string nameLower = name;
        transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::tolower);

        if (nameLower.find(targetLower) != string::npos){

            results.push_back(entry.path());

        }

    }

    //  sort results 
    sort(results.begin(), results.end());

    if (results.empty()){
        cout << RED << "No match found!" << RESET << endl;
        cout << endl;
        return;
    }

    // print results
    for (auto &path : results){

        if (fs::is_directory(path)){
            cout << SKYBLUE << "[PATH]  " << path << RESET << endl;
        } 
        else if (fs::is_regular_file(path)){
            cout << GREEN << "[FILE] " << path << RESET << endl;
        } 
        else {
            cout << path << endl;
        }
    }

    cout << endl;
}

void navigate(fs::path &currentPath, string input){

    fs::path newPath = currentPath / input;
    if (fs::exists(newPath) && fs::is_directory(newPath)){

        currentPath = fs::canonical(newPath);

    } else {

        cout << RED << "Invalid directory!" << RESET << endl;

    }



}

int main(){
    
    
    fs::path currentPath = fs::current_path();

    while (true){

        
        system("cls");
        cout << "===== Explorer =====" << endl;
        cout << endl;
        cout << "Current Path > " << YELLOW << currentPath << RESET << endl; // yellow
        cout << endl;
        cout << left
         << setw(2) << "ls : List Files" 
         << "|" << setw(2) << "create : Create" 
         << "|" << setw(2) << "delete : Delete"
         << "|" << setw(2) << "open : Open"
         << "|" << setw(2) << "back : Back"
         << "|" << setw(2) << "rename : Rename"
         << "|" << setw(2) << "nav : Navigate"
         << "|" << setw(2) << "search : Search"
         << "|" << setw(2) << "ex : Exit" 
         << endl;
        cout << endl;
        
        string op;

        cout << BLUE;  // blue
        getline(cin, op);
        cout << RESET;
        
        cout << endl;

        if (op == "ls"){

            for (auto &entry : fs::directory_iterator(currentPath)){

                if (fs::is_directory(entry.path())){

                    cout << SKYBLUE << ">"<< entry.path().filename().string() << RESET << endl;
                    cout << endl;

                }else if (fs::is_regular_file(entry.path())){

                    cout << GREEN << entry.path().filename().string() << RESET << endl;
                    cout << endl;

                }else{

                    cout << entry.path().filename().string() << endl;
                    cout << endl;

                }

            }

        }else if(op.find("create") == 0){

            string name = op.substr(7);
            createItem(currentPath, name);

        }else if(op.find("delete") == 0){

            string name = op.substr(7);
            deleteItem(currentPath, name);

        }else if(op.find("open") == 0){

            string name = op.substr(5);
            openfile(currentPath, name);

        }else if(op == "back"){

            fs::path parent = currentPath.parent_path();
            if (parent == currentPath || parent.empty()){

                cout << RED << "Can't go back!" << RESET << endl;


            }else{

                currentPath = fs::canonical(parent);

            }

        }else if (op.find("rename") == 0){

            string rest = op.substr(7);
            int pos = rest.find(' ');

            if (pos == string::npos){

                cout << RED << "Invalid format! Use: rename old new" << RESET << endl;

            } else{

                string oldName = rest.substr(0, pos);
                string newName = rest.substr(pos + 1);

                renameItem(currentPath, oldName, newName);

            }

        }else if (op.find("nav") == 0){

            string path = op.substr(4);
            navigate(currentPath, path);

        }else if(op.find("search") == 0){

            cout << "DEBUG: search triggered\n";   //  add this

            string name = op.substr(7);
            searchItem(currentPath, name);

        }else if (op == "ex"){

            break;

        }else{

            cout << RED << "Invalid Choice" << RESET << endl;

        }

        system("pause");

    }

}

