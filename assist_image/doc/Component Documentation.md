<p>This page is generated automatically.</p><p>Here you can find all the components listed in the factory for the plugin <strong>assist_image</strong>.</p>

 + Data<\ref DataDataassistimageBufferImageData>

 + Data<\ref DataDataassistimageImageTransform>

 + Data<\ref DataDataassistimageIntrinsicMatrixData>

 + Data<\ref DataDataassistimageCornersData>

 + Data<\ref DataDataassistimageProjectionMatrixData>

 + \ref ComponentassistimageStereo3DEstimation

 + \ref ComponentassistimageVolumicImageSelector

 + \ref ComponentassistimageVolumicImageStreamer

 + \ref ComponentassistimageChangeImageResolution

 + \ref ComponentassistimageImageComposite

 + \ref ComponentassistimageImageConvertor

 + \ref ComponentassistimageImageExport

 + \ref ComponentassistimageImageFlip

 + \ref ComponentassistimageImageInsight


\defgroup Component Component


\defgroup Componentassist assist
\ingroup Component


\defgroup Componentassistimage assist::image
\ingroup Componentassist


\defgroup ComponentassistimageChangeImageResolution ChangeImageResolution
\ingroup Componentassistimage
<h2>Description:</h2>
<p>* The `ChangeImageResolution` node rescales an input image to a target
   * resolution using bilinear interpolation. It reacts to modifications or
   * validation events on the input image or resolution and produces a resized
   * `BufferImageData` with preserved channel structure.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>image_in</strong>: Input image to be resized</li><li><strong>resolution</strong>: Target resolution for output image</li></ul><h3>Output Links:</h3><ul><li><strong>image_out</strong>: Resized output image</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `ChangeImageResolution` node rescales an input image to a target
   * resolution using bilinear interpolation. It reacts to modifications or
   * validation events on the input image or resolution and produces a resized
   * `BufferImageData` with preserved channel structure.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[image_in resolution image_out ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>image_in</b> : Input image to be resized</li>
<li><b>resolution</b> : Target resolution for output image</li>
<li><b>image_out</b> : Resized output image</li>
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


\defgroup ComponentassistimageImageComposite ImageComposite
\ingroup Componentassistimage
<h2>Description:</h2>
<p>* The `ImageComposite` task builds a mosaic image from a list of input images.
   * Images are arranged in rows according to a user-defined number of images
   * per line. The node computes the maximal dimensions within each column and
   * row, allocates a large output buffer, and copies each image into its proper
   * location to generate a composite grid.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>number_image_line</strong> (<em>int</em>): Number of images per row in the mosaic</li></ul><h3>Input Links:</h3><ul></ul><h3>Output Links:</h3><ul><li><strong>channels</strong>: Output composite mosaic image</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul><li><strong>image</strong>: List of input images to assemble</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `ImageComposite` task builds a mosaic image from a list of input images.
   * Images are arranged in rows according to a user-defined number of images
   * per line. The node computes the maximal dimensions within each column and
   * row, allocates a large output buffer, and copies each image into its proper
   * location to generate a composite grid.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[channels ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>image</b> : List of input images to assemble</li>
<li><b>channels</b> : Output composite mosaic image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>number_image_line</b> : Number of images per row in the mosaic</li>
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


\defgroup ComponentassistimageImageConvertor ImageConvertor
\ingroup Componentassistimage
<h2>Description:</h2>
<p>* The `ImageConvertor` component transforms an incoming `BufferImageData`
   * into another image representation selected by the user. It listens for
   * modifications of the input image, validates that the data is ready, and
   * invokes the proper conversion backend dynamically based on the configured
   * output type.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>type</strong> (<em>assist::core::ListOption<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > ></em>): Select the output image type</li></ul><h3>Input Links:</h3><ul><li><strong>input</strong>: Input image data to convert</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `ImageConvertor` component transforms an incoming `BufferImageData`
   * into another image representation selected by the user. It listens for
   * modifications of the input image, validates that the data is ready, and
   * invokes the proper conversion backend dynamically based on the configured
   * output type.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[input ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>input</b> : Input image data to convert</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>type</b> : Select the output image type</li>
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


\defgroup ComponentassistimageImageExport ImageExport
\ingroup Componentassistimage
<h2>Description:</h2>
<p>* The `ImageExport` node exports a 2D input image to a specified file path
   * in PGM (grayscale) or PPM (RGB) format when a scheduler signal is received.
   * It handles 8-bit single-slice images and ensures the file is saved only
   * once per unique path to avoid redundant writes.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>path</strong> (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): Output image path (PGM/PPM or directory)</li></ul><h3>Input Links:</h3><ul><li><strong>image</strong>: Input image to export</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `ImageExport` node exports a 2D input image to a specified file path
   * in PGM (grayscale) or PPM (RGB) format when a scheduler signal is received.
   * It handles 8-bit single-slice images and ensures the file is saved only
   * once per unique path to avoid redundant writes.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[image ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>image</b> : Input image to export</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>path</b> : Output image path (PGM/PPM or directory)</li>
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


\defgroup ComponentassistimageImageFlip ImageFlip
\ingroup Componentassistimage
<h2>Description:</h2>
<p>* The `ImageFlip` task vertically flips an input image each time a signal is
   * received. It mirrors the image along the horizontal axis by reversing the
   * order of scanlines and outputs the resulting flipped `BufferImageData`.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>image</strong>: Input image to flip vertically</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `ImageFlip` task vertically flips an input image each time a signal is
   * received. It mirrors the image along the horizontal axis by reversing the
   * order of scanlines and outputs the resulting flipped `BufferImageData`.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[image ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>image</b> : Input image to flip vertically</li>
<li><b>out</b> : Vertically flipped output image</li>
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


\defgroup ComponentassistimageImageInsight ImageInsight
\ingroup Componentassistimage
<h2>Description:</h2>
<p>* The `ImageInsight` node extracts basic metadata from an input image,
   * providing its resolution (width, height, depth) and number of channels.
   * This information can be used downstream for processing or validation
   * within the task graph.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>image</strong>: Input image data</li></ul><h3>Output Links:</h3><ul><li><strong>resolution</strong>: Resolution of the input image (width, height, depth)</li><li><strong>channels</strong>: Number of channels in the input image</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `ImageInsight` node extracts basic metadata from an input image,
   * providing its resolution (width, height, depth) and number of channels.
   * This information can be used downstream for processing or validation
   * within the task graph.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[image resolution channels ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>image</b> : Input image data</li>
<li><b>resolution</b> : Resolution of the input image (width, height, depth)</li>
<li><b>channels</b> : Number of channels in the input image</li>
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


\defgroup ComponentassistimageStereo3DEstimation Stereo3DEstimation
\ingroup Componentassistimage
<h2>Description:</h2>
<p>* The `Stereo3DEstimation` node computes 3D points from corresponding 2D
   * points in two camera views using their projection matrices. For each
   * point pair, it iteratively refines the 3D position by projecting between
   * the two camera rays and averaging the result. The number of iterations
   * is configurable through a parameter.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>iterations</strong> (<em>unsigned int</em>): Number of refinement iterations</li></ul><h3>Input Links:</h3><ul><li><strong>pointsA</strong>: 2D points from camera A</li><li><strong>pointsB</strong>: 2D points from camera B</li><li><strong>cameraAProjection</strong>: Projection matrix of camera A</li><li><strong>cameraBProjection</strong>: Projection matrix of camera B</li></ul><h3>Output Links:</h3><ul><li><strong>3Dpoints</strong>: Computed 3D points from stereo correspondence</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `Stereo3DEstimation` node computes 3D points from corresponding 2D
   * points in two camera views using their projection matrices. For each
   * point pair, it iteratively refines the 3D position by projecting between
   * the two camera rays and averaging the result. The number of iterations
   * is configurable through a parameter.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[pointsA pointsB cameraAProjection cameraBProjection 3Dpoints ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>pointsA</b> : 2D points from camera A</li>
<li><b>pointsB</b> : 2D points from camera B</li>
<li><b>cameraAProjection</b> : Projection matrix of camera A</li>
<li><b>cameraBProjection</b> : Projection matrix of camera B</li>
<li><b>3Dpoints</b> : Computed 3D points from stereo correspondence</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>iterations</b> : Number of refinement iterations</li>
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


\defgroup ComponentassistimageVolumicImageSelector VolumicImageSelector
\ingroup Componentassistimage
<h2>Description:</h2>
<p>* The `VolumicImageSelector` node outputs a single 2D slice from a volumetric
   * image input based on a user-specified ID. The ID parameter is clamped to the
   * available slice range and selecting a slice automatically updates the output
   * image for any modifications, validations, or parameter changes.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>id</strong> (<em>assist::core::TRange<1, int></em>): Slice ID to select</li></ul><h3>Input Links:</h3><ul><li><strong>imageIn</strong>: Volumic image input</li></ul><h3>Output Links:</h3><ul><li><strong>imageOut</strong>: Selected 2D image output</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `VolumicImageSelector` node outputs a single 2D slice from a volumetric
   * image input based on a user-specified ID. The ID parameter is clamped to the
   * available slice range and selecting a slice automatically updates the output
   * image for any modifications, validations, or parameter changes.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[imageIn imageOut ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>imageIn</b> : Volumic image input</li>
<li><b>imageOut</b> : Selected 2D image output</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>id</b> : Slice ID to select</li>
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


\defgroup ComponentassistimageVolumicImageStreamer VolumicImageStreamer
\ingroup Componentassistimage
<h2>Description:</h2>
<p>* The `VolumicImageStreamer` node extracts 2D slices from a volumetric input
   * image. It iterates through a configurable range of slice indices, wraps
   * around when reaching the end, and outputs each slice as a 2D image on
   * scheduler signals, modification events, or validation triggers.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>id</strong> (<em>assist::core::Vec<2, unsigned int></em>): Slice id range</li></ul><h3>Input Links:</h3><ul><li><strong>imageIn</strong>: Volumic image input</li></ul><h3>Output Links:</h3><ul><li><strong>imageOut</strong>: 2D image output slice</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `VolumicImageStreamer` node extracts 2D slices from a volumetric input
   * image. It iterates through a configurable range of slice indices, wraps
   * around when reaching the end, and outputs each slice as a 2D image on
   * scheduler signals, modification events, or validation triggers.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[imageIn ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>imageIn</b> : Volumic image input</li>
<li><b>imageOut</b> : 2D image output slice</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>id</b> : Slice id range</li>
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


\defgroup Data Data


\defgroup DataDataassistimageBufferImageData Data<assist::image::BufferImageData>
\ingroup Data
<h2>Description:</h2>
<p>* The `BufferImageData` class represents an image buffer storing pixel data
   * in memory, supporting 2D and volumetric images. It manages width, height,
   * number of channels, pixel depth, and volume depth, and provides methods to
   * resize, copy, and access raw image data. The class enables direct manipulation
   * of image bytes while preserving image dimensions and structure, supporting
   * downstream image processing tasks.</p>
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
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>connect(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Connect to a node</li>
<li><b>disconnect(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Connect to a node</li>
<li><b>get_value_str(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
<li><b>print(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
<li><b>set_value_str(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
</ul>
</details>


\defgroup DataDataassistimageCornersData Data<assist::image::CornersData>
\ingroup Data
<h2>Description:</h2>
<p>* The `CornersData` class represents the four corner points of a quadrilateral in 3D space,
   * providing constructors from origin and edge vectors or explicit corner points. It offers
   * accessors for individual corners, as well as for the X and Y edge vectors, and supports
   * streaming operators for serialization and deserialization. This class is useful for
   * geometric calculations, planar transformations, and calibration tasks in 3D space.</p>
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
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>connect(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Connect to a node</li>
<li><b>disconnect(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Connect to a node</li>
<li><b>get_value_str(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
<li><b>print(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
<li><b>set_value_str(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
</ul>
</details>


\defgroup DataDataassistimageImageTransform Data<assist::image::ImageTransform>
\ingroup Data
<h2>Description:</h2>
<p>* The `ImageTransform` class encapsulates a 3D transformation for an image or object,
   * including translation (position), scaling, and rotation (orientation). It provides
   * simple getter and setter methods to manipulate or retrieve the position vector,
   * scale vector, and orientation quaternion, enabling consistent geometric transformations
   * within a 3D space or image processing pipeline.</p>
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
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>connect(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Connect to a node</li>
<li><b>disconnect(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Connect to a node</li>
<li><b>get_value_str(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
<li><b>print(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
<li><b>set_value_str(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
</ul>
</details>


\defgroup DataDataassistimageIntrinsicMatrixData Data<assist::image::IntrinsicMatrixData>
\ingroup Data
<h2>Description:</h2>
<p>* The `IntrinsicMatrixData` class encapsulates the intrinsic parameters of a camera,
   * including focal lengths (fx, fy), skew (s), and principal point coordinates (x0, y0),
   * along with optional distortion coefficients. It provides constructors from explicit
   * parameters or 3×3 matrices, accessor methods, streaming operators, and a method to
   * generate the corresponding 3×3 camera matrix, allowing integration with computer
   * vision and 3D reconstruction pipelines.</p>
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
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>connect(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Connect to a node</li>
<li><b>disconnect(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Connect to a node</li>
<li><b>get_value_str(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
<li><b>print(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
<li><b>set_value_str(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
</ul>
</details>


\defgroup DataDataassistimageProjectionMatrixData Data<assist::image::ProjectionMatrixData>
\ingroup Data
<h2>Description:</h2>
<p>* The `ProjectionMatrixData` class encapsulates a 3x4 camera projection matrix, providing
   * constructors from 3x4, 4x4, intrinsic/extrinsic matrices, and stream operators for I/O.
   * It enables projecting 3D points to 2D image coordinates and back, decomposing the projection
   * matrix into intrinsic (K) and extrinsic (R, camera position) components, and generating
   * OpenGL-compatible projection and modelview matrices. This class is essential for 3D computer
   * vision, camera calibration, and graphics pipelines involving perspective transformations.</p>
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
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>connect(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Connect to a node</li>
<li><b>disconnect(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Connect to a node</li>
<li><b>get_value_str(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
<li><b>print(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
<li><b>set_value_str(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
</ul>
</details>


