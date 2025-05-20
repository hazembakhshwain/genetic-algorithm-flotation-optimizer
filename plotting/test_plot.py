from plot import draw_circuit

if __name__ == "__main__":
    vector = [0, 1, 2, 3, 0, 4, 5]  # test vector
    img_path = draw_circuit(vector, fname="vector_0123045")
    print("Circuit diagram saved to:", img_path)
