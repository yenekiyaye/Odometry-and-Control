FROM osrf/ros:humble-desktop-full

ARG USERNAME=dere
ARG USER_UID=1000
ARG USER_GID=1000

# Install basic packages
RUN apt-get update && apt-get install -y nano

# Install necessary ROS 2 Control and Gazebo packages
RUN apt-get update && apt-get install -y \
    ros-humble-controller-manager \
    ros-humble-ros2-control \
    ros-humble-ros2-controllers \
    ros-humble-ign-ros2-control \
    ros-humble-ros-gz \
    ros-humble-robot-localization \
    ros-humble-tf-transformations python3-transforms3d \
    ros-humble-plotjuggler-ros \
    xterm \
    libserial-dev \
    && rm -rf /var/lib/apt/lists/*


# Create user 'dere' and set up sudo/base shell config
RUN groupadd --gid $USER_GID $USERNAME \
    && useradd --uid $USER_UID --gid $USER_GID -m $USERNAME \
    && apt-get update \
    && apt-get install -y sudo python3-pip git vim \
    && echo "$USERNAME ALL=(root) NOPASSWD:ALL" > /etc/sudoers.d/$USERNAME \
    && chmod 0440 /etc/sudoers.d/$USERNAME \
    && rm -rf /var/lib/apt/lists/*

# 1. Source default ROS setup
RUN echo 'source /opt/ros/humble/setup.bash' >> /home/$USERNAME/.bashrc


# 2. Set custom prompt
RUN echo 'export PS1="\e[34mdere@acer\e[0m \W\$ "' >> /home/$USERNAME/.bashrc

# Isolate Humble ROS 2 network
ENV ROS_DOMAIN_ID=60

USER $USERNAME
WORKDIR /home/$USERNAME/humble_ws

RUN rosdep update

# Launch bash and execute the source command using the specific username 'dere'
CMD ["/bin/bash", "-c", "source /home/dere/humble_ws/install/setup.bash && exec /bin/bash"]
