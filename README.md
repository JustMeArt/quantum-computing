# Quantum computing

What I build while learning quantum computing: small simulators in C to see how it works underneath, and Qiskit for running circuits. It grows as I learn.

## C simulators: `c-sim/`

A quantum state is a list of numbers, one amplitude per possible result. A gate changes that list. I write the C code myself.

- **`1qSim`**: one qubit with X, H, Z and measuring.
- **`2qSim`**: two qubits with X, H, CNOT and measuring. It began with one function per gate and qubit (`hGate0`, `hGate1`). `applyGate` replaces those for any one-qubit gate. The old functions are still there on purpose, to show the way.

Qubit 0 is the rightmost digit, as in Qiskit.

```bash
cd c-sim/2qSim
gcc main.c -o main -lm
./main
```

[Quaggle](https://quaggle.vercel.app/playground), my site for learning quantum computing, runs on a TypeScript version of this code. "Under the hood" on its playground goes through `applyGate` line by line.

## Qiskit: `qiskit/`

- **`bell.py`**: a Bell state on the simulator, then a check of which real IBM quantum computers are available. That second part needs a saved IBM Quantum account.

```bash
cd qiskit
uv run bell.py
```

## Visuals: `visuals/`

- **`h-gate-rotation.html`**: the H gate as a half turn around a tilted axis. Open it in a browser.
