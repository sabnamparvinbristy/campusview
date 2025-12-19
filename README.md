## 📋 Project Overview

Campus View is an interactive 2D graphics simulation built with OpenGL and GLUT that renders a detailed campus scene with day/night cycles, animated elements, and interactive controls. The project demonstrates computer graphics concepts including transformations, animations, and user interaction.

## ✨ Features

### 🌗 Day/Night Cycle
- **Day Mode**: Bright blue sky, green grass, white clouds
- **Night Mode**: Dark blue sky with stars, moon, illuminated street lights
- **Real-time switching** between modes

### 🏫 Campus Environment
- University buildings with detailed architecture
- Trees and vegetation
- Hills in the background
- National flag with circular emblem
- Animated clouds moving across the sky

### 🚌 Interactive Elements
- **Moving Bus**: Animated bus traveling along the road
- **Street Lights**: Automatically illuminate during night mode
- **Animated Clouds**: Continuously moving cloud formations

### 🎮 User Controls
- **Keyboard Controls**:
  - `S`: Start/Stop bus animation
  - `D`: Switch to Day mode
  - `N`: Switch to Night mode
- **Arrow Keys**: Camera/view movement (panning)

## 🖼️ Visual Elements

### Day Mode
- Bright blue sky background
- Yellow sun
- White clouds
- Green trees and grass
- Light gray buildings

### Night Mode
- Dark blue sky with stars
- Moon with crater details
- Illuminated street lights with glow effect
- Darkened buildings and vegetation
- White road markings

### Animated Components
1. **Bus**: Moves horizontally across the screen
2. **Clouds**: Drift slowly from left to right
3. **Street Lights**: Only illuminated during night mode

## 🛠️ Technical Implementation

### Graphics Functions
- **Circle Drawing**: Uses trigonometric functions for smooth circles
- **Rectangle Drawing**: Utilizes GL_QUADS for 2D shapes
- **Transformation**: OpenGL matrix operations for positioning
- **Animation**: GLUT idle function for continuous updates

### Key Components
1. **`circle()`**: Draws elliptical shapes using polygon approximation
2. **`myDisplay()`**: Main rendering function
3. **`my_keyboard()`**: Handles keyboard input
4. **`busMove()`**: Bus animation logic
5. **`cloud_move_right()`**: Cloud animation logic

## 📸 Screenshots

### Day Mode
![Day Mode](https://github.com/sabnamparvinbristy/campusview/blob/df913877c47f073428b69a2ddd5f3efacc91479e/Screenshot%20(21).png)

### Night Mode  
![Night Mode](https://github.com/sabnamparvinbristy/campusview/blob/acf0144dc160a9908935f8010d628f558ad830a3/Screenshot%20(22).png)
