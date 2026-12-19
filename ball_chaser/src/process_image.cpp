#include "ros/ros.h"
#include "ball_chaser/DriveToTarget.h"
#include <sensor_msgs/Image.h>

// Define a global client that can request services
ros::ServiceClient client;

// This function calls the command_robot service to drive the robot in the specified direction
void drive_robot(float lin_x, float ang_z)
{
    // Request a service and pass the velocities to it to drive the robot
    ball_chaser::DriveToTarget srv;
    srv.request.linear_x = lin_x;
    srv.request.angular_z = ang_z;

    if (!client.call(srv))
        ROS_ERROR("Failed to call service command_robot");
}

// This callback function continuously executes and reads the image data
void process_image_callback(const sensor_msgs::Image img)
{

    int white_pixel = 255;

    // Count the bright white pixels in the left, middle and right thirds of the image
    int left = 0, mid = 0, right = 0;

    // Each pixel is 3 bytes in a row: red, green, blue
    for (int row = 0; row < (int)img.height; row++) {
        for (int col = 0; col < (int)img.width; col++) {
            int i = row * img.step + col * 3;
            if (img.data[i] == white_pixel && img.data[i + 1] == white_pixel && img.data[i + 2] == white_pixel) {
                if (col < (int)img.width / 3)
                    left++;
                else if (col < 2 * (int)img.width / 3)
                    mid++;
                else
                    right++;
            }
        }
    }

    // Drive toward the side with the most white pixels, or stop if there are none
    if (left + mid + right == 0)
        drive_robot(0.0, 0.0);   // no ball: stop
    else if (mid >= left && mid >= right)
        drive_robot(0.5, 0.0);   // ball in the middle: go forward
    else if (left > right)
        drive_robot(0.0, 0.5);   // ball on the left: turn left
    else
        drive_robot(0.0, -0.5);  // ball on the right: turn right
}

int main(int argc, char** argv)
{
    // Initialize the process_image node and create a handle to it
    ros::init(argc, argv, "process_image");
    ros::NodeHandle n;

    // Define a client service capable of requesting services from command_robot
    client = n.serviceClient<ball_chaser::DriveToTarget>("/ball_chaser/command_robot");

    // Subscribe to /camera/rgb/image_raw topic to read the image data inside the process_image_callback function
    ros::Subscriber sub1 = n.subscribe("/camera/rgb/image_raw", 10, process_image_callback);

    // Handle ROS communication events
    ros::spin();

    return 0;
}
