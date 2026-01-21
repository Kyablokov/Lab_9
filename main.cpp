#include <iostream>
#include <vector>
#include <string>


template <class T, class Key, class Val>
struct GroupInfo{
    Key key;
    int count;
    T minElem;
    T maxElem;
    Val sum;
    double avg;
};

template <class T, class KeyF, class ValueF>
auto groupStats(T* arr, int n, KeyF keyFunc, ValueF valueFunc){
    
    using Key = decltype(keyFunc(arr[0]));
    using Val = decltype(valueFunc(arr[0]));

    std::vector<GroupInfo<T, Key, Val>> res;




    for(int i = 0; i < n; ++i){

        Key key = keyFunc(arr[i]);
        Val val = valueFunc(arr[i]);
        bool in_it = false;
        for (int j = 0; j < res.size(); ++j){
            if (res[j].key == key){
                in_it = true;
                res[j].count +=1;
                if (res[j].minElem > arr[i]) {res[j].minElem = arr[i];}
                else if (res[j].maxElem < arr[i]) {res[j].maxElem = arr[i];}
                res[j].sum += val;
                res[j].avg = static_cast<double>(res[j].sum )/ res[j].count;
                break;
            }
        }
        if (in_it == false){
            GroupInfo<T,Key,Val> new_one;
            new_one.key = key;
            new_one.count = 1;
            new_one.minElem = arr[i];
            new_one.maxElem = arr[i];
            new_one.sum = val;
            new_one.avg = val;
            
            res.push_back(new_one);
        }

    }
    return res;

}

int main(){
    std::cout << "\nFirst test:" << std::endl;
    int massive[] = {11,333,21,43,54,73,31};
    int size = 7;

    auto result = groupStats(massive,size,[](int x){return x % 10;},[](int x){return x;});
    
    for (int i = 0; i < result.size(); ++i){
        std::cout << "\nGroup № " << i + 1 << std::endl; 
        std::cout << "Key: " << result[i].key << std::endl;
        std::cout << "Count: " << result[i].count<< std::endl;
        std::cout << "Min: " << result[i].minElem << std::endl;
        std::cout << "Max: " << result[i].maxElem << std::endl;
        std::cout << "Sum: " << result[i].sum << std::endl;
        std::cout << "Avg: " << result[i].avg << std::endl;
    }



    std::cout << "\nSecond test:" << std::endl;
    double massive_d[] = {11.1,-5.2,21.4,4,5.82,73,-100};
    int size_d = 7;

    auto result_d = groupStats(massive_d,size_d,
        [](double x)
        {
            if (x<0) {return 0;}
            else if(x>=0 && x <= 10) {return 1;}
            else {return 2;}
        },
        [](double x){return x;});
    
    for (int i = 0; i < result_d.size(); ++i){
        std::cout << "\nGroup № " << i + 1 << std::endl; 
        std::cout << "Key: " << result_d[i].key << std::endl;
        std::cout << "Count: " << result_d[i].count<< std::endl;
        std::cout << "Min: " << result_d[i].minElem << std::endl;
        std::cout << "Max: " << result_d[i].maxElem << std::endl;
        std::cout << "Sum: " << result_d[i].sum << std::endl;
        std::cout << "Avg: " << result_d[i].avg << std::endl;
    }

    std::cout << "\nThird test:" << std::endl;
    std::string massive_s[] = {"Test", "Testing", "Maybe", "smth"};
    int size_s = 4;

    auto result_s = groupStats(massive_s,size_s,[](std::string x){return x[0];},[](std::string x){return x.length();});
    
    for (int i = 0; i < result_s.size(); ++i){
        std::cout << "\nGroup № " << i + 1 << std::endl; 
        std::cout << "Key: " << result_s[i].key << std::endl;
        std::cout << "Count: " << result_s[i].count<< std::endl;
        std::cout << "Min: " << result_s[i].minElem << std::endl;
        std::cout << "Max: " << result_s[i].maxElem << std::endl;
        std::cout << "Sum: " << result_s[i].sum << std::endl;
        std::cout << "Avg: " << result_s[i].avg << std::endl;
    }
    return 0;   
}