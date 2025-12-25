#include <iostream>
#include <vector>
#include <windows.h>
#include <unistd.h>

typedef double (*add_func)(double, double);
typedef double (*power_func)(double, int);
typedef double (*circleArea_func)(double);
typedef double (*mean_func)(const std::vector<double>&);

int main() {
    sleep(2);
    
    HINSTANCE handle = LoadLibrary("libmiptlib.so");
    
    add_func add = (add_func)GetProcAddress(handle, "_ZN7miptlib3addEdd");
    power_func power = (power_func)GetProcAddress(handle, "_ZN7miptlib5powerEdi");
    circleArea_func circleArea = (circleArea_func)GetProcAddress(handle, "_ZN7miptlib10circleAreaEd");
    mean_func mean = (mean_func)GetProcAddress(handle, "_ZN7miptlib4meanERKSt6vectorIdSaIdEE");
    
    std::cout << add(3, 4) << std::endl;
    std::cout << power(2, 5) << std::endl;
    std::cout << circleArea(5) << std::endl;
    
    std::vector<double> data = {1, 2, 3, 4, 5};
    std::cout << mean(data) << std::endl;
    
    FreeLibrary(handle);
    
    return 0;
}
