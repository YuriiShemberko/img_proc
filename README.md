## Summary
This is an example of using C++ with OpenCV for image processing.

## What it does
The program takes 2 images, one of them is a mask, another is a colorful image.
Then it finds contours defined by a mask, breaks the colorful image onto polygons, and re-paints the polygons using the most common color in that polygon.

## Prereqs to build and run
- CMake
- OpenCV
