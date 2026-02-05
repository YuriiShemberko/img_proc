# Summary
This is an example of using C++ with OpenCV for image processing.

## What it does
The program takes 2 images, one of them is a mask, another is a colorful image.
Then it finds contours defined by a mask, breaks the colorful image onto polygons, and re-paints the polygons using the most common color in that polygon.

## Prereqs to build and run
- CMake
- OpenCV

## Step by step on macOS (terminal)

1. install opencv with `brew install opencv`
2. install cmake with `brew install cmake`
3. clone this repo
4. cd into `img_proc` folder
5. mkdir `build`
6. cd into `build`
7. run `cmake ..`
8. run `cmake --build `
9. run `./img_proc`

## Result

The program will output a message to a console saying how much time the image conversion took.
And the resulting image could be found near the executible, see `result.png`

### Console output:
<img width="567" height="53" alt="image" src="https://github.com/user-attachments/assets/dcfce5a6-7b50-4c25-9a9b-9fc48f21a126" />

### Resulting image:
<img width="3840" height="2160" alt="result" src="https://github.com/user-attachments/assets/c243df53-cca1-4f2b-bc3b-acb9b400a4dc" />
