#include <micro_ros_arduino.h>
#include <stdio.h>
#include <rcl/rcl.h>
#include <rcl/error_handling.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>

#include <std_msgs/msg/int32.h>

#include <WiFi.h>
#include <std_msgs/msg/int32.h>

#define SERIAL_PORT Serial

rcl_publisher_t publisher;
std_msgs__msg__Int32 msg;
rclc_support_t support;
rcl_allocator_t allocator;
rcl_node_t node;
rclc_executor_t executor;
rcl_timer_t timer;

int counter = 0;

void timer_callback(rcl_timer_t * timer, int64_t last_call_time)
{
  RCLC_UNUSED(last_call_time);
  if (timer != NULL) {
    msg.data = counter;
    rcl_publish(&publisher, &msg, NULL);
    counter++;
  }
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  // Connect Micro-ROS over Wi-Fi
  set_microros_wifi_transports("KK", "kusakung207", "10.250.160.76", 8888);
  SERIAL_PORT.println(F("Trying again..."));
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
      delay(500);
      Serial.print(".");
  }
  Serial.println("\n✅ Connected!");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());

  allocator = rcl_get_default_allocator();

  // Init support
  rclc_support_init(&support, 0, NULL, &allocator);

  // Create node
  rclc_node_init_default(&node, "karn", "", &support);

  // Create publisher for Int32
  rclc_publisher_init_default(
    &publisher,
    &node,
    ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Int32),
    "counter_topic");

  // Create timer (1s)
  rclc_timer_init_default(
    &timer,
    &support,
    RCL_MS_TO_NS(1000),
    timer_callback);

  // Create executor
  rclc_executor_init(&executor, &support.context, 1, &allocator);
  rclc_executor_add_timer(&executor, &timer);

}

void loop() {
  rclc_executor_spin_some(&executor, RCL_MS_TO_NS(100));
  
}
