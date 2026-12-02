#include <bits/stdc++.h>

using namespace std;

auto color_swap = [](char c){
    switch(c){
        case 'r':return 6;
        case 'o':return 1;
        case 'y':return 2;
        case 'g':return 3;
        case 'b':return 4;
        case 'v':return 5;
        default: return -1;    
    }
};

auto run_program(const string& program) {
    long result = 0;
    int pos = 1;
    for(int i = 0; i <= (int)program.size()-1; i++ ){
        int dest = color_swap(program[i]);
    //    cout << program[i] << " | Dest: " << dest << " | Pos: " << pos << " | Result: " << result<<"\n";
        if (pos >= dest){
            result += 6 - pos + dest;
        }else{
            result += dest - pos;   
        }
        pos = dest;
    }
    return result + 1;
}

int main(){
    int result1 = 0;
    int result2 = 0;

    // tape = "roygbv"; 
    string program;
    ifstream file("input.txt");
    getline(file, program);

    result1 = run_program(program);
    cout << "Result1: "<< result1<< "\n";

    sort(program.begin(), program.end(), [](const char& a, const char& b){return color_swap(a) > color_swap(b);});
    result2 = run_program(program);
    cout << "Result2: "<< result2<< "\n";
    
    return 0;
}