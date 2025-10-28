# import data_getter
import numpy as np
from biqbin import Biqbin
from bqp import read_data_bqp, read_data_bqp_json, read_solution_bqp
from utils.data_getters import DataGetterAdjacencyJson, DataGetterMaxCutDefault, DataGetterQUBOJson, DataGetterBase
import json
import scipy as sp
from utils.logger import console_logger

class DataGetterBQPDefault(DataGetterMaxCutDefault):
    """
    Uses the default C implementation of biqbin_general_bqp, reads and parses bqp instance file and parses
    into the adjacency matrix.
    """
    def read_file(self, filename):
        console_logger.warn("BQP reading is a PLACEHOLDER FUNCTION")
        self.filename = filename
        self.adj_matrix = read_data_bqp(filename)
        return self.adj_matrix

dgbqp = DataGetterBQPDefault()
biq = Biqbin(dgbqp, console_logger)
params = {"bqp": "test"}
biq.compute("tests/bqp.data", params)