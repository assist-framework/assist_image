<p>This page is generated automatically.</p><p>Here you can find all the components listed in the factory for the plugin <strong>assist_image_gl</strong>.</p>

 + \ref ComponentassistimageutilsProjectionMatrixCamera

 + \ref ComponentassistimageutilsProjectionMatrixComposite

 + \ref ComponentassistimageutilsProjectionMatrixToCorners

 + \ref ComponentassistimageutilsOpenCV3D2DConverter

 + \ref ComponentassistimageutilsProjectionMatrix2D3DConverter

 + \ref ComponentassistimageutilsGLProjectionMatrix

 + \ref ComponentassistimagestreamerOpenGlStreamer

 + \ref ComponentassistimageutilsTextureRendering


\defgroup Component Component


\defgroup Componentassist assist
\ingroup Component


\defgroup Componentassistimage image
\ingroup Componentassist


\defgroup Componentassistimagestreamer assist::image::streamer
\ingroup Componentassistimage


\defgroup ComponentassistimagestreamerOpenGlStreamer OpenGlStreamer
\ingroup Componentassistimagestreamer
<h2>Description:</h2>
<p>* The `OpenGlStreamer` component renders an OpenGL scene to an offscreen framebuffer
     * and outputs the resulting image as a `BufferImageData`. It allows configuring
     * the camera, resolution, and near/far planes. Optionally, the image can be vertically
     * flipped. The task is triggered by a scheduler signal and handles the full
     * OpenGL context initialization, rendering, and image readback.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>resolution</strong> (<em>assist::core::Vec<2, unsigned int></em>): Resolution of the output image</li><li><strong>cameraId</strong> (<em>unsigned int</em>): Index of the camera to render</li><li><strong>zNear</strong> (<em>double</em>): Near plane distance for OpenGL rendering</li><li><strong>zFar</strong> (<em>double</em>): Far plane distance for OpenGL rendering</li><li><strong>flip</strong> (<em>bool</em>): Flip the output image vertically</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenGlStreamer` component renders an OpenGL scene to an offscreen framebuffer
     * and outputs the resulting image as a `BufferImageData`. It allows configuring
     * the camera, resolution, and near/far planes. Optionally, the image can be vertically
     * flipped. The task is triggered by a scheduler signal and handles the full
     * OpenGL context initialization, rendering, and image readback.<ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>image</b> : Rendered image output</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>resolution</b> : Resolution of the output image</li>
<li><b>cameraId</b> : Index of the camera to render</li>
<li><b>zNear</b> : Near plane distance for OpenGL rendering</li>
<li><b>zFar</b> : Far plane distance for OpenGL rendering</li>
<li><b>flip</b> : Flip the output image vertically</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup Componentassistimageutils assist::image::utils
\ingroup Componentassistimage


\defgroup ComponentassistimageutilsGLProjectionMatrix GLProjectionMatrix
\ingroup Componentassistimageutils
<h2>Description:</h2>
<p>* The `GLProjectionMatrix` component captures the current OpenGL viewport
     * resolution and model-view matrix, storing them as output data. It also
     * provides a `VisualModel` subclass for visualization, which can compute
     * the bounding box and draw the projection state in an OpenGL context.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>resolution</b> : Resolution of the viewport</li>
<li><b>projectionMatrix</b> : Computed projection matrix</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistimageutilsOpenCV3D2DConverter OpenCV3D2DConverter
\ingroup Componentassistimageutils
<h2>Description:</h2>
<p>* The `OpenCV3D2DConverter` component maps 3D positions to 2D pixel coordinates
     * using an input projection matrix. It takes a vector of 3D points and outputs
     * the corresponding 2D positions, updating whenever the input points or projection
     * matrix changes.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>input</strong>: Input 3D positions</li><li><strong>projectionMatrix</strong>: Projection matrix for 3D->2D conversion</li></ul><h3>Output Links:</h3><ul><li><strong>output</strong>: Output 2D pixel positions</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCV3D2DConverter` component maps 3D positions to 2D pixel coordinates
     * using an input projection matrix. It takes a vector of 3D points and outputs
     * the corresponding 2D positions, updating whenever the input points or projection
     * matrix changes.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[input projectionMatrix output ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>input</b> : Input 3D positions</li>
<li><b>output</b> : Output 2D pixel positions</li>
<li><b>projectionMatrix</b> : Projection matrix for 3D->2D conversion</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistimageutilsProjectionMatrix2D3DConverter ProjectionMatrix2D3DConverter
\ingroup Componentassistimageutils
<h2>Description:</h2>
<p>* The `ProjectionMatrix2D3DConverter` component converts 2D pixel positions from
     * an input image into 3D coordinates using the defined image corners and resolution.
     * It outputs a vector of 3D points and reacts to modifications in the input positions,
     * image resolution, or corner data to update the 3D coordinates dynamically.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>input</strong>: Input 2D positions</li><li><strong>resolution</strong>: Resolution of the image</li><li><strong>corners</strong>: Corners of the image in 3D space</li></ul><h3>Output Links:</h3><ul><li><strong>output</strong>: Output 3D positions</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `ProjectionMatrix2D3DConverter` component converts 2D pixel positions from
     * an input image into 3D coordinates using the defined image corners and resolution.
     * It outputs a vector of 3D points and reacts to modifications in the input positions,
     * image resolution, or corner data to update the 3D coordinates dynamically.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[input resolution corners output ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>input</b> : Input 2D positions</li>
<li><b>output</b> : Output 3D positions</li>
<li><b>resolution</b> : Resolution of the image</li>
<li><b>corners</b> : Corners of the image in 3D space</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistimageutilsProjectionMatrixCamera ProjectionMatrixCamera
\ingroup Componentassistimageutils
<h2>Description:</h2>
<p>* The `ProjectionMatrixCamera` component creates a camera that uses an input
     * projection matrix and viewport resolution to compute OpenGL model-view
     * and projection matrices. It supports updating matrices when inputs or
     * parameters change, maintains aspect ratio, and allows retrieving the
     * camera position and orientation for rendering purposes.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>show</strong> (<em>bool</em>): Show the object</li><li><strong>drawzNear</strong> (<em>double</em>): Near clipping plane in OpenGL rendering</li><li><strong>drawzFar</strong> (<em>double</em>): Far clipping plane in OpenGL rendering</li><li><strong>keepRatio</strong> (<em>bool</em>): Maintain image aspect ratio</li></ul><h3>Input Links:</h3><ul><li><strong>projection</strong>: Input projection matrix</li><li><strong>resolution</strong>: Viewport resolution</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `ProjectionMatrixCamera` component creates a camera that uses an input
     * projection matrix and viewport resolution to compute OpenGL model-view
     * and projection matrices. It supports updating matrices when inputs or
     * parameters change, maintains aspect ratio, and allows retrieving the
     * camera position and orientation for rendering purposes.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[projection resolution ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>projection</b> : Input projection matrix</li>
<li><b>resolution</b> : Viewport resolution</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>show</b> : Show the object</li>
<li><b>drawzNear</b> : Near clipping plane in OpenGL rendering</li>
<li><b>drawzFar</b> : Far clipping plane in OpenGL rendering</li>
<li><b>keepRatio</b> : Maintain image aspect ratio</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistimageutilsProjectionMatrixComposite ProjectionMatrixComposite
\ingroup Componentassistimageutils
<h2>Description:</h2>
<p>* The `ProjectionMatrixComposite` component combines intrinsic and extrinsic camera matrices
     * to compute the full projection matrix used for 2D-to-3D and 3D-to-2D transformations.
     * This node outputs a `ProjectionMatrixData` object representing the camera's ModelView transformation.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>intrinsicMatrix</strong>: Intrinsic matrix of the camera</li><li><strong>extrinsicMatrix</strong>: Extrinsic matrix of the camera</li></ul><h3>Output Links:</h3><ul><li><strong>projectionMatrix</strong>: Computed projection matrix (ModelView)</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `ProjectionMatrixComposite` component combines intrinsic and extrinsic camera matrices
     * to compute the full projection matrix used for 2D-to-3D and 3D-to-2D transformations.
     * This node outputs a `ProjectionMatrixData` object representing the camera's ModelView transformation.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[intrinsicMatrix extrinsicMatrix projectionMatrix ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>intrinsicMatrix</b> : Intrinsic matrix of the camera</li>
<li><b>extrinsicMatrix</b> : Extrinsic matrix of the camera</li>
<li><b>projectionMatrix</b> : Computed projection matrix (ModelView)</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistimageutilsProjectionMatrixToCorners ProjectionMatrixToCorners
\ingroup Componentassistimageutils
<h2>Description:</h2>
<p>* The `ProjectionMatrixToCorners` component calculates the 3D positions of the four corners
     * of an image given a projection matrix, resolution, and depth. The optional `ProjectionMatrixToCornersViewer`
     * visualizes the camera frustum and the corner positions for debugging or visualization purposes.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>depth</strong> (<em>double</em>): Depth for 3D corner calculation</li><li><strong>drawCamera</strong> (<em>bool</em>): Enable visualization of camera frustum</li></ul><h3>Input Links:</h3><ul><li><strong>projectionMatrix</strong>: Model View matrix (can be generated by OpenCVModelViewComposite)</li><li><strong>resolution</strong>: Resolution of the image</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `ProjectionMatrixToCorners` component calculates the 3D positions of the four corners
     * of an image given a projection matrix, resolution, and depth. The optional `ProjectionMatrixToCornersViewer`
     * visualizes the camera frustum and the corner positions for debugging or visualization purposes.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[projectionMatrix resolution ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>projectionMatrix</b> : Model View matrix (can be generated by OpenCVModelViewComposite)</li>
<li><b>resolution</b> : Resolution of the image</li>
<li><b>corners</b> : Computed image corners in 3D</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>depth</b> : Depth for 3D corner calculation</li>
<li><b>drawCamera</b> : Enable visualization of camera frustum</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistimageutilsTextureRendering TextureRendering
\ingroup Componentassistimageutils
<h2>Description:</h2>
<p>* The `TextureRendering` component prepares an input image for rendering by
     * applying corner positioning, optional channel order (BGR), and vertical flipping.
     * It outputs a texture-ready image for OpenGL visualization. The task reacts
     * to modifications in input parameters to update the rendered texture.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>bgr</strong> (<em>bool</em>): Use BGR channel order for channels 3 and 4</li><li><strong>flipImage</strong> (<em>bool</em>): Flip the image vertically</li></ul><h3>Input Links:</h3><ul><li><strong>inputImage</strong>: Input image to render</li><li><strong>corners</strong>: Corners defining the image position</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>inputImage</b> : Input image to render</li>
<li><b>corners</b> : Corners defining the image position</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>bgr</b> : Use BGR channel order for channels 3 and 4</li>
<li><b>flipImage</b> : Flip the image vertically</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


