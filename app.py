import os
import subprocess
import streamlit as st

if not os.path.exists("./matrix_bin"):
    subprocess.run(["g++", "-O2", "matrix.cpp", "-o", "matrix_bin"], check=True)

st.title("C++ Matrix Multiplier")

mat_a_text = st.text_area("Matrix A (space-separated integers)", "1 2 3\n4 5 6")
mat_b_text = st.text_area("Matrix B (space-separated integers)", "7 8\n9 10\n11 12")

def parse_matrix(text):
    try:
        rows = [
            [int(x) for x in line.strip().split()]
            for line in text.strip().splitlines()
            if line.strip()
        ]
    except ValueError:
        return None
    if not rows or any(len(r) != len(rows[0]) for r in rows):
        return None
    return rows

if st.button("Multiply using C++"):
    a = parse_matrix(mat_a_text)
    b = parse_matrix(mat_b_text)

    if not a or not b:
        st.error("Enter valid integers with the same number of columns in every row.")
    else:
        cpp_input = f"{len(a)} {len(a[0])}\n"
        cpp_input += "\n".join(" ".join(map(str, r)) for r in a) + "\n"
        cpp_input += f"{len(b)} {len(b[0])}\n"
        cpp_input += "\n".join(" ".join(map(str, r)) for r in b) + "\n"

        result = subprocess.run(
            ["./matrix_bin"],
            input=cpp_input,
            text=True,
            capture_output=True,
            check=True,
        )

        output = result.stdout.strip()
        if output.startswith("ERROR:"):
            st.error(output)
        else:
            st.subheader("Resultant Matrix")
            st.code(output)
