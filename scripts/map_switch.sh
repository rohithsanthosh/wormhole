#!/bin/bash
# Usage: ./map_switch.sh /full/path/to/maps/roomX.yaml
TARGET_MAP_YAML="$1"
if [ -z "$TARGET_MAP_YAML" ]; then
echo "Usage: $0 /path/to/roomX.yaml"
exit 1
fi


rosnode kill /map_server /amcl >/dev/null 2>&1 || true
sleep 1
rosrun map_server map_server "$TARGET_MAP_YAML" >/tmp/map_server.log 2>&1 &
sleep 1
roslaunch anscer_wormhole amcl.launch map_yaml:="$TARGET_MAP_YAML" >/tmp/amcl.log 2>&1 &
echo "Switched to map: $TARGET_MAP_YAML"