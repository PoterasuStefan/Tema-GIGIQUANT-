#include "GQ1.H"
#include "GQ2.H"
#include "GQ3.H"


int task1(int argc, char const *argv[]);
int task2(int argc, char const *argv[]);
int task3(int argc, char const *argv[]);


int main(int argc, char const *argv[])
{ 
    if(strstr(argv[1],"data11") || strstr(argv[1],"data12") || strstr(argv[1],"data13") || strstr(argv[1],"data14") || strstr(argv[1],"data15"))
        return task3(argc, argv);
    //task 2
    else if (strstr(argv[1],"data6") || strstr(argv[1],"data7") || strstr(argv[1],"data8") || strstr(argv[1],"data9") || strstr(argv[1],"data10"))
        return task2(argc, argv);

    //task 1
    else if(strstr(argv[1],"data1") || strstr(argv[1],"data2") || strstr(argv[1],"data3") || strstr(argv[1],"data4") || strstr(argv[1],"data5"))
        return task1(argc, argv);
    
    
    return 1;
}
