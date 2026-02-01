import os
import sys

def create_component(component_name):
    base_dir = os.getcwd()
    components_dir = os.path.join(base_dir, "components")
    component_dir = os.path.join(components_dir, component_name)

    # 1. Create components directory if it doesn't exist
    if not os.path.exists(components_dir):
        os.makedirs(components_dir)
        print("Created components/ directory")

    # 2. Create component directory
    if os.path.exists(component_dir):
        print(f"Component '{component_name}' already exists.")
        sys.exit(1)

    os.makedirs(component_dir)
    print(f"Created component: {component_name}")

    # File paths
    c_file = os.path.join(component_dir, f"{component_name}.c")
    h_file = os.path.join(component_dir, f"{component_name}.h")
    cmake_file = os.path.join(component_dir, "CMakeLists.txt")

    # 3. Create .h file
    with open(h_file, "w") as f:
        guard = f"{component_name.upper()}_H"
        f.write(f"""#ifndef {guard}
#define {guard}

void {component_name}_init(void);

#endif // {guard}
""")

    # 4. Create .c file
    with open(c_file, "w") as f:
        f.write(f"""#include "{component_name}.h"
#include "esp_log.h"

static const char *TAG = "{component_name}";

void {component_name}_init(void)
{{
    ESP_LOGI(TAG, "{component_name} initialized");
}}
""")

    # 5. Create CMakeLists.txt
    with open(cmake_file, "w") as f:
        f.write(f"""idf_component_register(
    SRCS "{component_name}.c"
    INCLUDE_DIRS "."
)
""")

    print("Component files created successfully.")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("Usage: python create_component.py <component_name>")
        sys.exit(1)

    create_component(sys.argv[1])
