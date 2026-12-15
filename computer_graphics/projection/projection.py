# /// script
# requires-python = ">=3.15"
# dependencies = [
#     "marimo>=0.23.11",
#     "matplotlib>=3.11.2",
#     "numpy>=2.5.5",
#     "plotly>=7.2.0",
# ]
# ///

import marimo

__generated_with = "0.25.2"
app = marimo.App()


@app.cell
def _():
    import marimo as mo
    import numpy as np
    import matplotlib.pyplot as plt
    from mpl_toolkits.mplot3d.art3d import Poly3DCollection

    return Poly3DCollection, np, plt


@app.cell
def _(np):
    def perform_orthogonal_projection(obj):
        P_ortho_matrix = np.matrix(
            "1,0,0,0;\
            0,1,0,0;\
            0,0,0,0;\
            0,0,0,1"
        )
        print(f"P_ortho_matrix=\n{P_ortho_matrix}")
        img = P_ortho_matrix @ np.c_[obj, np.ones(obj.shape[0])].T
        # remove homo point from
        return img[:-1, :].T


    def perform_prespective_projection(obj, depth):
        P_presp_matrix = np.matrix(
            f"1,0,0,0;\
            0,1,0,0;\
            0,0,1,0;\
            0,0,{1 / depth},1"
        )
        print(f"P_prespective_matrix=\n{P_presp_matrix}")
        img = P_presp_matrix @ np.c_[obj, np.ones(obj.shape[0])].T
        print(f"Intermediate projection=\n{img.T}")
        # adjust the 'w' value
        M = img / img[-1, :]
        # remove homo point from
        return M[:-1, :].T


    return perform_orthogonal_projection, perform_prespective_projection


@app.cell
def _(np):
    def calc_wide_difference_between_front_back_face(projected_obj):
        def calc_width(obj, i, j):
            return np.linalg.norm(obj[i] - obj[j])

        # [0, 1, 2, 3],  # Front polygon
        front_width = calc_width(projected_obj, 0, 1)
        # [4, 5, 6, 7],  # Back polygon
        back_width = calc_width(projected_obj, 4, 5)

        return {
            "Width of the projected front face:": back_width,
            "Width of the projected back face:": front_width,
            "Width Ratio:": back_width / front_width,
        }


    return (calc_wide_difference_between_front_back_face,)


@app.cell
def _(np):
    # defining the object (cube)
    object = np.matrix(
        "-40,-40,40;\
        40,-40,40;\
        40,40,40;\
        -40,40,40;\
        -40,-40,120;\
        40,-40,120;\
        40,40,120;\
        -40,40,120"
    )
    print("The object Points:\n", object)
    return (object,)


@app.cell
def _(object, perform_orthogonal_projection):
    obj_ortho_proj = perform_orthogonal_projection(object)
    print("\nProjected Object Points:\n", obj_ortho_proj)
    return (obj_ortho_proj,)


@app.cell
def _(object, perform_prespective_projection):
    obj_prespective_proj = perform_prespective_projection(object, depth=63)
    print("\nProjected Object Points:\n", obj_prespective_proj)
    return (obj_prespective_proj,)


@app.cell
def _(calc_wide_difference_between_front_back_face, obj_ortho_proj):
    print(calc_wide_difference_between_front_back_face(obj_ortho_proj))
    return


@app.cell
def _(calc_wide_difference_between_front_back_face, obj_prespective_proj):
    print(calc_wide_difference_between_front_back_face(obj_prespective_proj))
    return


@app.cell
def _(Poly3DCollection, plt):
    def draw_cube(object, title):
        # Define the six faces using vertex indices
        faces = [
            [0, 1, 2, 3],
            [4, 5, 6, 7],
            [0, 1, 5, 4],
            [2, 3, 7, 6],
            [0, 3, 7, 4],
            [1, 2, 6, 5],
        ]

        fig = plt.figure()
        ax = fig.add_subplot(111, projection="3d")
        ax.axis("equal")
        ax.set_title(title)

        # Create polygon faces
        polygons = [object[face] for face in faces]

        cube = Poly3DCollection(polygons, edgecolors="black", alpha=0.5)

        ax.add_collection3d(cube)
        ax.set_aspect("equal")

        # Set coordinate limits
        ax.set_xlim(-50, 50)
        ax.set_ylim(-50, 50)
        ax.set_zlim(0, 150)

        ax.set_xlabel("X")
        ax.set_ylabel("Y")
        ax.set_zlabel("Z")

        # plt.show()
        fig.savefig(f"{title}.png")
        return fig


    return (draw_cube,)


@app.cell
def _(draw_cube, object):
    draw_cube(object, "Original Cube object")
    return


@app.cell
def _(draw_cube, obj_ortho_proj):
    draw_cube(obj_ortho_proj, "Orthogonally projected form")
    return


@app.cell
def _(draw_cube, obj_prespective_proj):
    draw_cube(obj_prespective_proj, "Prespective Projected form")
    return


@app.cell
def _(plt):
    # import matplotlib.pyplot as plt
    from matplotlib.patches import Polygon
    from matplotlib.collections import PatchCollection


    def draw_cube_2d(object):

        faces = [
            [0, 1, 2, 3],
            [4, 5, 6, 7],
            [0, 1, 5, 4],
            [2, 3, 7, 6],
            [0, 3, 7, 4],
            [1, 2, 6, 5],
        ]

        # Orthographic projection onto XY plane
        projected = object[:, :2]

        fig, ax = plt.subplots()

        polygons = [Polygon(projected[face], closed=True) for face in faces]

        cube = PatchCollection(polygons, edgecolors="black", alpha=0.5)

        ax.add_collection(cube)

        ax.autoscale_view()
        ax.set_aspect("equal")

        ax.set_xlabel("X")
        ax.set_ylabel("Y")

        return fig

    return (draw_cube_2d,)


@app.cell
def _(draw_cube_2d, obj_ortho_proj):
    draw_cube_2d(obj_ortho_proj)
    return


@app.cell
def _(draw_cube_2d, obj_prespective_proj):
    draw_cube_2d(obj_prespective_proj)
    return


@app.cell
def _():
    return


if __name__ == "__main__":
    app.run()
