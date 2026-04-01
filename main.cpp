#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <vector>

struct Point{
    // 编号
    int index;
    // 序号
    std::string numberic;
    // 经度
    double longitude;
    // 纬度
    double latitude;
    // 海拔 (米)
    double altitude;
    // 高斯3度投影EX
    double gauss_3EX;
    // 高斯3度投影NY
    double gauss_3NY;
    // 距离 (公里)
    double distance;
    // 方位角 (度)
    double angle;
    // 备注
    std::string remark;

    Point(std::ifstream &file){
        file >> index;
        file >> numberic;
        file >> longitude;
        file >> latitude;
        file >> altitude;
        file >> gauss_3EX;
        file >> gauss_3NY;
        file >> distance;
        file >> angle;
        file >> remark;
    }

    double calc_distance(Point data){
        double x = data.longitude - longitude;
        double y = data.latitude - latitude;

        return std::sqrt(x * x + y * y);
    }

    void print(){
        std::cout << index << ' ';
        std::cout << numberic << ' ';
        std::cout << longitude << ' ';
        std::cout << latitude << ' ';
        std::cout << altitude << ' ';
        std::cout << gauss_3EX << ' ';
        std::cout << gauss_3NY << ' ';
        std::cout << distance << ' ';
        std::cout << angle << ' ';
        std::cout << remark << ' ';
        std::cout << std::endl;
    }
};





int main(){
    std::ifstream file;
    file.open("轨迹点.txt");
    std::vector<Point> data;
    const int lines = 36;

    for(int i = 0; i < lines; i++){
        Point p(file);
        data.push_back(p);
    }

    for(int i = 0; i < lines - 1; i++){
        Point p = data.at(i);
        p.print();
        std::cout<< p.calc_distance(data.at(i+1)) << std::endl;
    }


    return 0;
}
