# livox_fastlio_ros1

## 1.安装livox_SDK2
如果不安装则编译后面会报错，
[官网连接](https://github.com/Livox-SDK/Livox-SDK2/blob/master/README.md)

```
mkdir -p ~/livox_ws/src && cd ~/livox_ws/src
git clone https://github.com/LuminovaBeta/livox_fastlio_ros1.git .
```

## Build the Livox ROS Driver 2
```
cd ~/livox_ws/src/livox_ros_driver2
source /opt/ros/noetic/setup.sh
./build.sh ROS1
```
## source
```
source source ~/livox_ws/devel/setup.sh
```
