# import data_getter
import numpy as np
from biqbin import Biqbin
from utils.data_getters import DataGetterAdjacencyJson, DataGetterMaxCutDefault, DataGetterQUBOJson, DataGetterBase
import json
import scipy as sp
from utils.logger import console_logger
import spdlog as spd
from mpi4py import MPI

comm = MPI.COMM_WORLD
rank = comm.Get_rank()
size = comm.Get_size()

console_logger.critical(f"PY - {size = }; {rank = }")
# logger.setLevel(10)
biq = Biqbin(DataGetterAdjacencyJson(), console_logger)
biq.run_heuristic()
biq.compute("tests/g05_60.0.json", {"bleep": "bloop"})

class PyBiqbin(Biqbin):
    def run_heuristic(self):
        self.console_logger.debug("PYT - PyBiqbin.run_heuristic(self)")
        return 13


dg = DataGetterMaxCutDefault()

py_heur_log = spd.FileLogger(
    "CustomPythonLogger", "CPL.log", True, True, True)
py_heur_log.set_level(spd.LogLevel.DEBUG)
py_heur_log.critical(f'{py_heur_log.name()} started')
pybiq = PyBiqbin(dg, py_heur_log)
params = {
    "what": "params",
    "where": "pyCompute"
}
pybiq.compute("tests/mc60", params)
