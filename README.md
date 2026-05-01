# Robot Controller with ROS 2 Components and Action Server

This repository contains a modular robot controller implemented using **ROS 2 Humble**, featuring **C++ Components**, **tf2** for coordinate transformations, and **Action-based** communication.

## System Architecture

The project is split into three main logical parts to ensure modularity and scalability:

1.  **Action Server Component (C++)**: The "brain" of the operation. It calculates the robot's trajectory using `tf2` to look up the transform between `odom` and `base_footprint`. It provides real-time feedback and controls the robot via proportional control on `/cmd_vel`.
2.  **Action Client Component (C++)**: Acts as a bridge. It listens for goal requests on a standard ROS 2 topic (`/user_goal`) and forwards them to the Action Server using the ROS 2 Action protocol.
3.  **User Interface Node (Python)**: A lightweight terminal-based node that allows the user to input target coordinates (X, Y, Theta).

## How the Components Work

Instead of traditional standalone nodes, we use **ROS 2 Components**. This allows multiple nodes to be loaded into a single process (the `component_container`), which reduces communication overhead and improves system performance.

-   **Composition**: The nodes are built as shared libraries (`.so`) and registered using the `rclcpp_components` macro.
-   **Dynamic Loading**: The launch file `assignment.launch.py` starts a container and dynamically loads the Server and Client into it.

## The Action Interface

We use a custom action called `MoveToPose`. Actions are preferred over services for long-running tasks like navigation because they support **preemption** (canceling) and **feedback** (knowing the robot's position while it's moving).

### Action Structure (`MoveToPose.action`):
-   **Goal**: `x`, `y`, `theta` (Target position)
-   **Feedback**: `current_x`, `current_y` (Live updates)
-   **Result**: `success` (Final status)

## How to Run the Project

### 1. Build and Source
First, compile the workspace and source the setup files:
```bash
colcon build
source install/setup.bash
```

### 2. Launch the Simulation
Start the Gazebo simulation (Terminal 1):
```bash
ros2 launch bme_gazebo_sensors spawn_robot.launch.py
```

### 3. Launch the Controller Brain
Start the Component Container with the Action Server and Client (Terminal 2):
```bash
ros2 launch rt2_components assignment.launch.py
```

### 4. Start the User Interface
Run the UI node to begin sending commands (Terminal 3):
```bash
ros2 run rt2_controller ui_node
```

## Technical Highlights
-   **TF2 Integration**: Uses `tf_buffer` and `tf_listener` to accurately track the robot's pose regardless of odometry drift.
-   **Proportional Control**: Smoothly slows down the robot as it approaches the target to prevent overshoot.
-   **Hybrid Language Setup**: Combines C++ for performance-critical logic (Action Server) and Python for rapid UI development.
