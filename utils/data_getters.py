import numpy as np
import scipy as sp
import json
from functools import reduce
from math import gcd
from typing import Optional
from abc import abstractmethod
from utils.logger import console_logger

from biqbin import DataGetterBase, DataGetterMaxCutDefault

class DataGetter(DataGetterBase):
    def from_sparse(self, sparse_matrix):
        """Converts from sparse coo matrix to regular form

        Args:
            sparse_matrix (dict): scipy sparse coo matrix

        Returns:
            np.ndarray: regular form matrix
        """
        return sp.sparse.coo_matrix(
            (sparse_matrix['data'], (sparse_matrix['row'], sparse_matrix['col'])),
            shape=sparse_matrix['shape'], dtype='float'
        ).todense().getA()
    
    def optimize_input(self):    
        if self.optimize_input:
            unique_fields = set(self.adj_matrix.astype(int).flatten())
            greatest_common_divisor = reduce(gcd, unique_fields)
            if greatest_common_divisor > 1:
                self.adj_matrix /= greatest_common_divisor
                self.gcd = greatest_common_divisor
        
class DataGetterAdjacencyJson(DataGetter):
    """
    DataGetter for the Maxcut class, reads and parses json serialized dict with adj key and sparse coo matrix as value.
    """ 
    def read_file(self, filename) -> np.ndarray:
        with open(filename, "r") as f:
            mc_data = json.load(f)
            
        self.filename = filename
        self.adj_matrix = self.from_sparse(mc_data["adjacency"])
        
        adj_int = np.array(self.adj_matrix, dtype=np.int64)                
        if not np.all(self.adj_matrix == adj_int):
            raise ValueError("All values in the adjacency matrix need to be integers!")
        
        self.adj_n = self.adj_matrix.shape[0]
        
        console_logger.debug(f"PY  - Biqpin.data_getter.read_file({filename})")
        console_logger.debug(f"PY  - adj_n = {self.adj_n}")
        return self.adj_matrix
    
    def problem_instance(self) -> np.ndarray | None:
        return self.adj_matrix
    
    def problem_instance_name(self) -> str:
        return self.filename
    

class DataGetterQUBOJson(DataGetter):
    """Reads qubo instance file, should be a json dictionary with "qubo" key
    and a COO sparse matrix with data, row and col. Indices starts from zero.
    """
    def __init__(self) -> None:
        self.qubo = None
        
    def problem_instance_name(self) -> str:
        """Get the instance file path

        Returns:
            str: path to instance file
        """
        return self.filename

    def problem_instance(self):
        """Gets the qubo

        Returns:
            nd.ndarray: qubo in a numpy array
        """
        return self.qubo
    
    def read_file(self, filename):
        with open(filename, "r") as f:
            self.qubo_data = json.load(f)
        self.qubo = self.from_sparse(self.qubo_data["qubo"])
        return self.qubo
    
    
    def _qubo2maxcut(self, qubo: np.ndarray) -> np.ndarray:
        """Convert qubo to adjacency matrix that biqbin can read

        Args:
            qubo (np.ndarray): qubo as 2d numpy array
        Returns:
            np.ndarray: adjacency matrix for max cut problem
        """
        
        q_sym = 1/2*(qubo.T + qubo)

        q_int = np.array(q_sym, dtype=np.int64)                
        if not np.all(q_sym == q_int):
            raise ValueError("All QUBO values need to be integers!")
        
        Qe_plus_c = -np.array([(np.sum(q_sym, 1))])
        np.fill_diagonal(q_sym, 0)

        return np.block([
            [q_sym, Qe_plus_c.T],
            [Qe_plus_c, np.zeros((1, 1))]
        ])