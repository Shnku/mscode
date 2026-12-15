# Three-Dimensional Projection (Orthographic and Perspective)

## Aim

To project a three-dimensional object onto a plane in Python using **orthographic projection** and **perspective projection**, and to compare the two.

## Input Data

The object is a cube of side length 80, standing in front of the projection plane.

- Front face lies at $z = 40$.
- Back face lies at $z = 120$.

### Cube Vertices

| Vertex | Coordinates |
| --- | --- |
| $V_1$ | $(-40, -40, 40)$ |
| $V_2$ | $(40, -40, 40)$ |
| $V_3$ | $(40, 40, 40)$ |
| $V_4$ | $(-40, 40, 40)$ |
| $V_5$ | $(-40, -40, 120)$ |
| $V_6$ | $(40, -40, 120)$ |
| $V_7$ | $(40, 40, 120)$ |
| $V_8$ | $(-40, 40, 120)$ |

### The Twelve Edges

The cube has twelve edges:

1. **Front face:** $V_1-V_2-V_3-V_4-V_1$
2. **Back face:** $V_5-V_6-V_7-V_8-V_5$
3. **Connecting edges:** $V_1-V_5$, $V_2-V_6$, $V_3-V_7$, and $V_4-V_8$.

**Your Own Projection Distance**

Let $N$ be the last two digits of your roll number.  
The centre of projection lies on the $z$-axis at:
$C = (0, 0, -d)$ where: $d = 50 + N$  
**Example:** A roll number ending in 47 gives:$N = 47,\qquad d = 50 + 47 = 97$  
Write your own $N$ and $d$ at the top of your answer sheet before you begin.

## The Two Projection Matrices

Use the following $4 \times 4$ matrices exactly as given, so that everybody's printed output can be compared.

The projection plane is $z = 0$ in both cases.

### Orthographic Projection

$$
P_{\text{ortho}} =
\begin{bmatrix}
1 & 0 & 0 & 0\\
0 & 1 & 0 & 0\\
0 & 0 & 0 & 0\\
0 & 0 & 0 & 1
\end{bmatrix}
$$

### Perspective Projection

$$
P_{\text{perspective}} =
\begin{bmatrix}
1 & 0 & 0 & 0\\
0 & 1 & 0 & 0\\
0 & 0 & 0 & 0\\
0 & 0 & \frac{1}{d} & 1
\end{bmatrix}
$$

**Important:** After multiplying by the perspective matrix, the fourth coordinate comes out as:

$$
w = \frac{z}{d} + 1
$$

Divide the $x$ and $y$ coordinates by $w$ before plotting anything:

$$
x' = \frac{x}{w}, \qquad y' = \frac{y}{w}
$$

## Tasks

Write **ONE Python program** (`projection_<your roll no>.py`) that performs the following tasks.

### Task 1: Orthographic Projection

- Build the orthographic projection matrix.
- Apply it to all eight vertices.
- Print the projected coordinates.

### Task 2: Perspective Projection

- Build the perspective projection matrix using your own value of $d$.
- Apply it to all eight vertices.
- Perform the division by the fourth coordinate ($w$).
- Print the projected coordinates.

### Task 3: Measure and Compare

For each of the two projections, print:

1. Width of the projected front face.
2. Width of the projected back face.
3. Ratio of the back-face width to the front-face width.

$$
\text{Width Ratio} =
\frac{\text{Back-face width}}{\text{Front-face width}}
$$

### Task 4: Draw the Figures

- Draw two figures side by side:
  - One for orthographic projection.
  - One for perspective projection.
- Show all twelve edges in both figures.
- Use a $1:1$ aspect ratio.
- Show the axes and a grid.
- Save the resulting figure as a PNG file.

## Questions to Answer

Answer each question in your own words, using **two or three sentences**.

**Q1.** In the orthographic projection, the two faces come out exactly on top of each other. Why, and what information about the cube is lost?

**Q2.** In the perspective projection, which of the two faces comes out smaller, and why?

**Q3.** What ratio of back-face width to front-face width did you get? What would it approach if $d$ were made very large, and what would the picture then look like?

**Q4.** The perspective projection needs a division after the matrix multiplication, but the orthographic one does not. Explain why.

## Instructions and Important Notes

1. Build both matrices yourself. Do not use any ready-made projection facility such as `mplot3d`, `Axes3D`, or OpenGL.
2. Use the two matrices exactly as printed above. Another sign convention cannot be compared with anyone else's.
3. Do not forget the division by the fourth coordinate in the perspective case. Leaving it out is the most common mistake in this assignment, and it produces the orthographic picture instead.
4. Draw all twelve edges in both figures. In the orthographic figure, the four connecting edges come out as points. **That is correct**, and it is part of what the figure shows.
5. Print all coordinates to three decimal places.
6. Matplotlib is only for plotting the points you have computed.
7. Use a $1:1$ aspect ratio.
8. Create the figure folder first if you save your PNG file inside one.

## Submission

Submit your work at the end of the session as **one ZIP file named with your roll number**.

The ZIP file must contain:

- `projection_<your roll no>.py` — your Python program, with comments.
- The PNG figure produced by your program.
- One Word or PDF file containing:
  - Your $N$ and $d$.
  - The program output.
  - The generated figure.
  - Your answers to all four questions.
