#include <iostream>
#include <cmath>
#include <vector>

// 定义轨迹点结构体
struct TrajectoryPoint{
    double longitude;
    double latitude;
    double altitude;
    double gauss3EX;
    double gauss3NY;
    double distance;
    double azimuth;
    std::string remark;

    // 构造函数
    TrajectoryPoint(double lon,double lat,double alt,double ex,double ny,double dist,double azm,const std::string &rmk)
        : longitude(lon),latitude(lat),altitude(alt),gauss3EX(ex),gauss3NY(ny),distance(dist),azimuth(azm),remark(rmk){}
};

// 重载输出运算符，方便打印轨迹点信息
std::ostream &operator<<(std::ostream &os,const TrajectoryPoint &point){
    os << "Longitude: " << point.longitude << ", Latitude: " << point.latitude
        << ", Altitude: " << point.altitude << ", Gauss3EX: " << point.gauss3EX
        << ", Gauss3NY: " << point.gauss3NY << ", Distance: " << point.distance
        << ", Azimuth: " << point.azimuth << ", Remark: " << point.remark;
    return os;
}

// 轨迹距离计算函数（模板函数）
template<typename T>
T calculateDistance(const T &x1,const T &y1,const T &x2,const T &y2){
    return std::sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

// 方位角计算函数
double calculateAzimuth(double x1,double y1,double x2,double y2){
    double dx = x2 - x1;
    double dy = y2 - y1;
    double azimuth = std::atan2(dx,dy) * 180 / M_PI;
    if(azimuth < 0){
        azimuth += 360;
    }
    return azimuth;
}

// 轨迹点内插函数
TrajectoryPoint interpolatePoint(const TrajectoryPoint &p1,const TrajectoryPoint &p2,double ratio){
    double lon = p1.longitude + ratio * (p2.longitude - p1.longitude);
    double lat = p1.latitude + ratio * (p2.latitude - p1.latitude);
    double alt = p1.altitude + ratio * (p2.altitude - p1.altitude);
    double ex = p1.gauss3EX + ratio * (p2.gauss3EX - p1.gauss3EX);
    double ny = p1.gauss3NY + ratio * (p2.gauss3NY - p1.gauss3NY);
    double dist = p1.distance + ratio * (p2.distance - p1.distance);
    double azm = p1.azimuth + ratio * (p2.azimuth - p1.azimuth);
    std::string rmk = "Interpolated Point";
    return TrajectoryPoint(lon,lat,alt,ex,ny,dist,azm,rmk);
}

// 内联函数：检查是否为起始点
inline bool isStartingPoint(const TrajectoryPoint &point){
    return point.distance == 0 && point.azimuth == 0;
}

int main(){
    // 定义轨迹点数据数组
    std::vector<TrajectoryPoint> trajectoryPoints = {
        TrajectoryPoint(108.8909429, 34.24738615, 404.8725, 582071.417104, 3791461.776952, 0, 0, "起始点"),
        TrajectoryPoint(108.890149, 34.24774755, 404.9033, 581997.932308, 3791501.227948, 0.0834, 298.9, "轨迹点"),
        TrajectoryPoint(108.8890815, 34.24823975, 406.6402, 581899.117543, 3791554.969238, 0.19588, 299.2, "轨迹点"),
        // 可以继续添加更多轨迹点
    };

    // 计算距离和方位角
    for(size_t i = 1; i < trajectoryPoints.size(); ++i){
        TrajectoryPoint &current = trajectoryPoints[i];
        TrajectoryPoint &previous = trajectoryPoints[i - 1];
        current.distance = calculateDistance(previous.gauss3EX,previous.gauss3NY,current.gauss3EX,current.gauss3NY);
        current.azimuth = calculateAzimuth(previous.gauss3EX,previous.gauss3NY,current.gauss3EX,current.gauss3NY);
    }

    // 内插一个点
    TrajectoryPoint interpolated = interpolatePoint(trajectoryPoints[0],trajectoryPoints[1],0.5);

    // 输出结果
    std::cout << "Original Trajectory Points:" << std::endl;
    for(const auto &point : trajectoryPoints){
        std::cout << point << std::endl;
    }

    std::cout << "\nInterpolated Point:" << std::endl;
    std::cout << interpolated << std::endl;

    return 0;
}
