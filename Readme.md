# Image Processing Application Documentation

![usage example](img_filters_usage_example.png)

## Technologies Used

### Technologies:

- **Programming Language:** C++
    - **Framework:** Qt (modules: Qt Core, Qt GUI, Qt Widgets – window management, mouse events, and the `QPainter` rendering engine)
- **Build System:** CMake

---

## Running the Project:

### Method 0: Pre-built Release (Windows)
Download the latest release directory, unzip and run the exe.

---

> **Building from source:** The source code builds on **Windows** and **Linux**.
### Method 1: Running via Qt Creator
1. Install the Qt package along with the **Qt Creator** IDE (using the official *Qt Online Installer*).
2. Launch Qt Creator.
3. Select **File -> Open Project** and choose the **`CMakeLists.txt`** file located in the project's root directory.
4. In the project configuration window, select an available toolset (*Kit*, e.g., *Desktop Qt 6.x / MSVC, MinGW, or GCC*) and click **Configure Project**.
5. Click the **Run** button.

---

### Method 2: Building from the Command Line (CMake CLI)

If you have the Qt package and a compiler with CMake installed without Qt Creator:

1. Open a terminal in the project's root directory.
2. Configure the project by passing the path to the Qt libraries directory using the `-DCMAKE_PREFIX_PATH` flag:

   ```bash
   cmake -B build -S . -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/mingw_64"
   ```

   Replace `6.x.x` and the path with your local Qt installation (for example, `"$HOME/Qt/6.x.x/gcc_64"` on Linux with Qt Online Installer, or `"C:/Qt/6.x.x/msvc2022_64"` for MSVC on Windows).


3. Build the project:
   ```bash
   cmake --build build
   ```
4. Run the generated executable in build/ 

---

## 1. User Interface Description (Controls)
### Menu Bar

- **File -> Open** – opens a file dialog to select an image file (`.png`, `.xpm`, `.jpg`). After loading the image, the application automatically displays it in the main window and generates the initial histograms for the entire image (using the identity filter).

### Image Preview Area

- **Image Window (with scrollbars)** – displays the currently processed image. When the circular region mode (**Round**) is active, a red dashed outline appears on the image, marking the filter's area of effect.
- **Moving the Circular Region** – holding down the left mouse button inside the dashed circle and dragging the cursor allows you to freely move the center of the filtering region within the image boundaries.

### Histograms and Processing Mode Panel
- **Dropdown List (Lightness / RGB)** – switches the image processing mode and the visible set of histograms:
    - **Lightness** – filtering is performed exclusively on the image's lightness component; a single lightness histogram is displayed below.
    - **RGB** – filtering is performed on the selected color channels; three separate histograms (red, green, blue) and channel selection checkboxes are displayed below.
- **Channel Checkboxes (Red, Green, Blue)** *(visible in RGB mode)* – allow you to choose which color channels the filter should be applied to. Unchecked channels remain unchanged.

### Filter Control Panel
- **Filter application range (Full / Round)** – selects the area of effect for the filter:
    - **Full** – the filter is applied to the entire image.
    - **Round** – the filter is applied only to pixels inside the defined circle (enables the radius slider and the dashed outline on the image).
- **Radius Slider** *(active in Round mode)* – adjusts the radius of the circular filtering region in the range from $0$ to $500$ pixels and updates the outline preview in real time.
- **Matrix Filter Selection** – selects a predefined or custom $3 \times 3$ convolution filter:
    - **Identity** – identity filter (no changes).
    - **Blur** – averaging blur.
    - **Sharpening** – image sharpening.
    - **Bas-Relief** – bas-relief (emboss) effect.
    - **Edge Detection** – edge detection.
    - **Own** – custom filter matrix (unlocks the $3 \times 3$ grid of numeric fields).
- **$3 \times 3$ Grid (Own Matrix)** *(active when Own is selected)* – allows manual entry of weights for a custom convolution kernel (floating-point values ranging from $-100.00$ to $100.00$).
- **Shift** – numeric field setting a constant offset added to the convolution result of each pixel (range from $-255$ to $255$).
- **Divider** – numeric field allowing manual configuration of the convolution result divisor (range from $-100$ to $100$).
- **Divider set automatically** – when checked, disables manual editing of the divider and uses the default value for the selected filter (for a custom matrix, this is the sum of its weights). Changing the selected filter automatically restores this mode.
- **Apply** – runs the filtering process with the currently selected parameters on the base image, then refreshes the displayed image and all four histograms. Active only during full filter application range; when round filter application is set, the filtering process is refreshed automatically after changing the position or radius of the filtered area.  

---

## 2. Application Architecture

The application is designed using a layered architecture (**Model – Controller – View**) in C++ with the **Qt** framework:

- **View Layer:** The `MainWindow` and `ImageWindow` classes handle the layout of controls, image rendering, interactive dragging of the circular filtering region, and histogram presentation. `MainWindow` separates the source image (`image`) from the resulting image (`shown_image`), ensuring that subsequent filters are always applied to the clean original.
- **Controller Layer – Facade Pattern:** The `ImageProcessingFacade` class serves as the central interface between the UI and the processing logic. It stores the current application state (`Lightness` / `Rgb`), the selected region (`IFilterRegion`), the active matrix (`AbstractMatrixFilter`), and the RGB channel flags. When loading a new image, a temporary facade instance is used to generate the initial histograms without modifying the settings currently selected in the UI.
- **Model Layer:**
    - `IFilter` – common interface for filters (`RgbFilter`, `LightnessFilter`).
    - `IFilterRegion` – interface defining the filter's area of effect (`WholeRegion`, `RoundRegion`), providing a bounding box (`BoundingBox`) and a pixel containment test (`IsInRegion`).
    - `AbstractMatrixFilter` – base class for all $3 \times 3$ convolution kernels, computing the new pixel value along with the divider and shift.
    - `OutputData` and `Histogram` – data transfer structures passing the resulting image and generated charts to the view using smart pointers (`std::unique_ptr`), ensuring clear memory ownership management.

---

## 3. Algorithms Used

### Discrete Convolution ($3 \times 3$ Matrix Filtering)

For each pixel $(x, y)$ belonging to the selected filtering region, a new value is computed based on its $3 \times 3$ neighborhood and the weight matrix $K$:
$$V_{\text{new}} = \text{clamp}\left(\text{round}\left(\frac{1}{D} \sum_{i=-1}^{1} \sum_{j=-1}^{1} I(x+j, y+i) \cdot K(1+i, 1+j) + S\right), 0, 255\right)$$
where $D$ is the divider (treated as $1$ when $|D| \le 0.001$), and $S$ is the shift. For pixels outside the image boundaries, zero-padding is applied.

### Implemented Matrix Filters

#### Identity

$$
K = \begin{bmatrix} 0 & 0 & 0 \cr 0 & 1 & 0 \cr 0 & 0 & 0 \end{bmatrix}, \quad D = 1
$$

Leaves the pixel value unchanged.

#### Blur (Box Blur / Averaging Blur)

$$
K = \begin{bmatrix} 1 & 1 & 1 \cr 1 & 1 & 1 \cr 1 & 1 & 1 \end{bmatrix}, \quad D = 9
$$

Smooths the image by averaging the pixel value with its eight neighbors.

#### Sharpening

$$
K = \begin{bmatrix} 0 & -1 & 0 \cr -1 & 5 & -1 \cr 0 & -1 & 0 \end{bmatrix}, \quad D = 1
$$

High-pass filter.

#### Bas-Relief (Emboss)

$$
K = \begin{bmatrix} -1 & -1 & 0 \cr -1 & 1 & 1 \cr 0 & 1 & 1 \end{bmatrix}, \quad D = 1
$$

Directional differential filter (South East Filter) giving the image a three-dimensional embossed effect.

#### Edge Detection (Horizontal Edge Detection – Vertical Shift and Difference)

$$
K = \begin{bmatrix} 0 & -1 & 0 \cr 0 & 1 & 0 \cr 0 & 0 & 0 \end{bmatrix}, \quad D = 1
$$

#### Own (Custom Filter)

Uses any $3 \times 3$ matrix provided by the user. The default divider is automatically calculated as the sum of all matrix weights (or $1$ if the sum is close to zero).

### Lightness Mode (HSV Value) and Histograms

- **Lightness:** Defined as the $V$ (*Value*) component of the **HSV** color model, that is: $V = \max(R, G, B)$. In `Lightness` mode, convolution is performed on the $V$ values, and the original pixel color retains its hue ($H$) and saturation ($S$), adopting only the newly computed lightness $V_{\text{new}}$.
- **Histograms:** Regardless of the active processing mode, the application counts the pixel intensity distribution (across $256$ bins from $0$ to $255$) within the selected filtering region for all three RGB channels as well as the lightness component $V = \max(R, G, B)$.