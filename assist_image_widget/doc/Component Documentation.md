<p>This page is generated automatically.</p><p>Here you can find all the components listed in the factory for the plugin <strong>assist_image_widget</strong>.</p>

 + \ref ComponentassistimageImageClickViewer


\defgroup Component Component


\defgroup Componentassist assist
\ingroup Component


\defgroup Componentassistimage assist::image
\ingroup Componentassist


\defgroup ComponentassistimageImageClickViewer ImageClickViewer
\ingroup Componentassistimage
<h2>Description:</h2>
<p>* The `ImageClickViewer` component displays an input image and allows the user
     * to interactively click points on it. It maintains a list of clicked points,
     * renders crosses for visual feedback, supports point deletion, and outputs
     * the clicked points vector. It reacts to modifications in the image or cross
     * size and updates the display accordingly.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>crossSize</strong> (<em>unsigned int</em>): Size of the cross for points</li></ul><h3>Input Links:</h3><ul><li><strong>image</strong>: Input image to be displayed</li></ul><h3>Output Links:</h3><ul><li><strong>clickedPoints</strong>: Clicked points on the image</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `ImageClickViewer` component displays an input image and allows the user
     * to interactively click points on it. It maintains a list of clicked points,
     * renders crosses for visual feedback, supports point deletion, and outputs
     * the clicked points vector. It reacts to modifications in the image or cross
     * size and updates the display accordingly.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[image ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>image</b> : Input image to be displayed</li>
<li><b>clickedPoints</b> : Clicked points on the image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>crossSize</b> : Size of the cross for points</li>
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


