#include <GL/glut.h>  // GLUT, GLU, and OpenGL headers

// Function to display content
void display() {
    glClear(GL_COLOR_BUFFER_BIT);  // Clear the screen
    glFlush();                     // Render now
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);                      // Initialize GLUT
    glutInitDisplayMode(GLUT_SINGLE);           // Set display mode
    glutInitWindowSize(500, 500);               // Set window size
    glutInitWindowPosition(100, 100);           // Set window position
    glutCreateWindow("OpenGL Window");          // Create window with title

    glutDisplayFunc(display);                   // Register display callback

    glClearColor(0.0, 0.0, 0.0, 1.0);            // Set background color (black)
    glutMainLoop();                             // Enter event-processing loop
    return 0;
}