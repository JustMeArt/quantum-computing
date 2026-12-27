from qiskit import QuantumCircuit
from qiskit_aer import AerSimulator
from qiskit_ibm_runtime import QiskitRuntimeService

qc = QuantumCircuit(2)
qc.h(0); qc.cx(0, 1); qc.measure_all()
print(qc.draw())
counts = AerSimulator().run(qc, shots=1000).result().get_counts()
print("simulator:", counts)
assert set(counts) <= {"00", "11"}

s = QiskitRuntimeService()
print("login ok, backends:", [b.name for b in s.backends()])
print("least busy:", s.least_busy(operational=True, simulator=False).name)
