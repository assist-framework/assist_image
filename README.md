# Assist Image

Assist Image defines the common image data exchanged by acquisition, processing, rendering and simulation plugins. It separates the image representation from the tools used to display or edit it.

## Modules

- **`assist_image`** owns the shared image types and core operations.
- **`assist_image_gl`** uploads and renders images with OpenGL.
- **`assist_image_widget`** provides interactive image inspection in ASSIST applications.

Plugins can depend on the core module without pulling in the graphical integrations.
