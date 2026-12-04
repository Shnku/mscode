## labtest_213.py

"""
QUESTION/ TASK:

line segment: A(1,3) -> B(4,5)

transformations:
1) rotation about origin 90 degree anticlockwise
2) scaling about origin by (sx,sy)=(3,2)
"""

import numpy as np
import matplotlib.pyplot as plt


class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y
        self.h = 1

    def get_homogeneous_rep(self):
        return np.array([self.x, self.y, self.h]).transpose()

    def __repr__(self):
        return f"(x,y) = ({self.x}, {self.y})"


class Line:
    def __init__(self, start: Point, end: Point):
        self.start = start
        self.end = end

    def get_homogeneous_form(self):
        return np.array(
            [
                self.start.get_homogeneous_rep(),
                self.end.get_homogeneous_rep(),
            ]
        )


def plot_lines(line_org: Line, line_t: Line):
    plt.title("Original vs Transformed Line")
    plt.plot([line_org.start.x, line_org.end.x], [line_org.start.y, line_org.end.y])
    plt.plot([line_t.start.x, line_t.end.x], [line_t.start.y, line_t.end.y])
    plt.axis('equal')
    plt.grid(True)
    plt.savefig(f"{line_t}.png")
    plt.show()


# rotation matrix
def get_rotation_mat(angle):
    angle = np.deg2rad(angle)
    return np.array(
        [
            [np.cos(angle), -np.sin(angle), 0],
            [np.sin(angle), np.cos(angle), 0],
            [0, 0, 1],
        ]
    )


# scaling matrix
def get_scaling_mat(sx, sy):
    return np.array(
        [
            [sx, 0, 0],
            [0, sy, 0],
            [0, 0, 1],
        ]
    )


def apply_tranaformation_to_point(point: Point, matrix):
    print(f"apply transformation to point: {point}")
    ph = point.get_homogeneous_rep()
    t = matrix @ ph
    print(f"Transformed point: {t}")
    return t


if __name__ == "__main__":
    # define the line:
    # line segment: A(1,3) -> B(4,5)
    line = Line(Point(1, 3), Point(4, 5))
    A, B = line.start, line.end

    print("roll no: 213")

    # first transformation
    rot_matrix = get_rotation_mat(90)
    scl_matrix = get_scaling_mat(3, 2)

    print(f"The rotation matrix:\n{rot_matrix},\nThe scaling matrix:\n{scl_matrix}")

    # composite transformation matrix
    M = rot_matrix @ scl_matrix
    print("composite transformation matrix:\n", M)

    # Apply M to A and B. Print A′ and B′
    At = apply_tranaformation_to_point(A, M)
    Bt = apply_tranaformation_to_point(B, M)

    AB = line.get_homogeneous_form()
    AB_t = M @ AB.T
    print(f"transformrd AB=\n{AB_t}")

    # Form the composite matrix M′ for the same two transformations in the opposite order. Print it, apply it,
    # print A″ and B″, and print a line stating whether the two orders gave the same result.
    Mtt = scl_matrix @ rot_matrix
    print("composite transformation matrix for opposite order:\n", Mtt)
    # Apply Mtt to A and B. Print A′' and B′'
    Att = apply_tranaformation_to_point(A, Mtt)
    Btt = apply_tranaformation_to_point(B, Mtt)

    # Plotting the  lines with transformation performed ..
    line_t = Line(Point(At[0], At[1]), Point(Bt[0], Bt[1]))

    plot_lines(line, line_t)

    # Plotting the  lines with reversed order  transformation performed ..
    line_tt = Line(Point(Att[0], Att[1]), Point(Btt[0], Btt[1]))

    plot_lines(line, line_tt)

