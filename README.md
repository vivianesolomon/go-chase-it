# go-chase-it

My Go Chase It! project for Course 3 (ROS Essentials) of Udacity's Robotics Software Engineer Nanodegree. A differential-drive robot with a camera and a lidar lives in a furnished apartment in Gazebo. When a white ball comes into its camera's view, it turns toward the ball and drives to it.

Built for ROS Noetic and Gazebo 11.

## Layout

Two catkin packages:

```
my_robot/
├── launch/
│   ├── robot_description.launch   # robot_description, joint_state_publisher, robot_state_publisher
│   └── world.launch               # Gazebo with the apartment world, the robot, and RViz
├── meshes/
│   └── hokuyo.dae                 # lidar mesh
├── urdf/
│   ├── my_robot.xacro             # robot model
│   └── my_robot.gazebo            # differential drive, camera and lidar plugins, colors
└── worlds/
    ├── apartment.world            # furnished apartment, white ball outside
    └── empty.world
ball_chaser/
├── launch/
│   └── ball_chaser.launch         # drive_bot + process_image
├── src/
│   ├── drive_bot.cpp              # service server that drives the robot
│   └── process_image.cpp          # finds the ball in the camera image and asks drive_bot to steer
└── srv/
    └── DriveToTarget.srv          # float64 linear_x, float64 angular_z -> string msg_feedback
```

## Robot

| Part    | Shape    | Size                                  | Color |
|---------|----------|---------------------------------------|-------|
| Chassis | Box      | 0.5 x 0.3 x 0.1 m                     | Blue  |
| Wheels  | Cylinder | radius 0.12 m, length 0.05 m, at y = ±0.18 m | Black |
| Casters | Sphere   | radius 0.05 m, front and back at x = ±0.2 m |       |
| Camera  | Box      | 0.05 m cube on the front face, 800 x 800 RGB, 80° field of view | |
| Lidar   | Hokuyo   | on top of the chassis                 |       |

The differential drive plugin listens on `/cmd_vel`. The camera publishes `/camera/rgb/image_raw` and the lidar publishes `/scan`.

## World

The apartment from my [Build My World](https://github.com/vivianesolomon/gazebo-myrobot) project, furnished: a TV with a green couch facing it, two kitchen banquettes with marble-colored tops, a cafe table in a corner, and a cabinet. A white ball (radius 0.1 m) sits outside the building, out of the robot's sight, ready to be moved in front of it.

The world loads the `welcome` plugin from that project, which prints a welcome message. Without it, Gazebo logs that it couldn't load `libwelcome.so` and runs the world normally.

## Nodes

- **drive_bot** offers the `/ball_chaser/command_robot` service. Each request sets the robot's linear x and angular z velocities, publishes them on `/cmd_vel`, and replies with the velocities it set.
- **process_image** subscribes to the camera. In each frame it counts the pure-white pixels (255, 255, 255) in the left, middle and right thirds of the image, then calls `command_robot` to turn left, turn right or drive forward toward the third with the most. With no white pixels in view it asks the robot to stop.

## Run it

```sh
cd ~/catkin_ws/src
git clone https://github.com/vivianesolomon/go-chase-it.git
cd ~/catkin_ws
catkin_make
source devel/setup.bash
roslaunch my_robot world.launch
```

In a second terminal:

```sh
cd ~/catkin_ws
source devel/setup.bash
roslaunch ball_chaser ball_chaser.launch
```

In Gazebo, drag the white ball in front of the robot with the move tool. The robot turns toward it and drives to it.

To drive the robot by hand instead:

```sh
rosservice call /ball_chaser/command_robot "{linear_x: 0.5, angular_z: 0.0}"
```
