# OpenGL Ball Simulation

An interactive 3D ball simulation using OpenGL and GLUT, featuring physics-based ball movement with gravity, collision detection, and a free camera system.

## Features

- **3D Ball Physics**: Realistic ball movement with gravity and collision detection
- **Free Camera Control**: Navigate the 3D scene with keyboard and mouse controls
- **Interactive Environment**: Toggle simulation, adjust parameters, and visualize velocity vectors
- **Colorful 3D Room**: Checkered floor and colored walls for better spatial awareness

## Controls

### Camera Movement
- **Arrow Keys**: Move forward/backward/left/right
- **Page Up/Down**: Move up/down
- **W/S**: Move along up vector
- **1/2**: Yaw left/right
- **3/4**: Pitch up/down
- **5/6**: Roll clockwise/counterclockwise

### Simulation Controls
- **Space**: Start/stop simulation
- **R**: Reset ball to random position with random velocity
- **V**: Toggle velocity vector visualization
- **+/-**: Increase/decrease initial speed
- **Left Mouse Click**: Toggle coordinate axes

## Building and Running

### Prerequisites
- OpenGL
- GLUT (freeglut)
- GCC compiler

### On Linux (Ubuntu/Debian)
```bash
# Install dependencies
sudo apt-get update
sudo apt-get install freeglut3-dev

# Compile
g++ -o ball ball.cpp -lGL -lGLU -lglut

# Run
./ball
```

### On macOS
```bash
# Install dependencies (using Homebrew)
brew install freeglut

# Compile
g++ -o ball ball.cpp -framework OpenGL -framework GLUT

# Run
./ball
```

### On Windows
- Install MinGW or Visual Studio
- Download freeglut libraries
- Compile with appropriate linking flags

## Project Structure

```
.
├── ball.cpp          # Main ball simulation program
├── clock.cpp         # Clock/timer program
├── main.cpp          # Additional main program
├── README.md         # This file
└── .gitignore        # Git ignore rules
```

## Physics Implementation

The simulation implements:
- **Gravity**: Constant downward acceleration
- **Collision Detection**: With walls, floor, and ceiling
- **Restitution**: Energy loss during collisions (coefficient: 0.75)
- **Velocity Damping**: Objects come to rest when velocity is very low

## Code Highlights

- Custom sphere rendering using parametric equations
- Matrix-based camera transformations
- Real-time physics integration using Euler method
- Interactive parameter adjustment

## Future Enhancements

- Multiple balls
- Air resistance
- Different materials with varying restitution
- Better collision detection algorithms
- Improved graphics with textures and lighting

## Author

Muhammad Faiyaz

## License

This project is open source and available under the MIT License.
