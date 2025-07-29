from m5.params import *
from m5.proxy import *
from m5.util.fdthelper import *

from m5.SimObject import cxxMethod,SimObject,PyBindMethod,MetaSimObject

class PySimObject(MetaSimObject):
    def __new__(mcls, name, bases, dict):
        #adding to dict:
        if not "cxx_exports" in dict:
            dict["cxx_exports"]=[]
        dict["cxx_exports"]+=[
            PyBindMethod("setPyObj"),
            PyBindMethod("CCstartup")
        ]
        class PySimObjectBase:
            #this function ovveride a ccxMethod used in simulate
            def startup(self):
                #allow python function to override startup
                self.CCstartup()

        def getCCObject(self):
            #Override this function in order to highjack its result
            if not self._ccObject:
                res=SimObject.getCCObject(self)
                self.setPyObj(self)
                return res
            else:
                return SimObject.getCCObject(self)
        #adding PySimObjectBase to base classes
        bases=tuple(list(bases)+[PySimObjectBase])

        dict["getCCObject"]=getCCObject
        cls=super().__new__(mcls, name, bases, dict)
        return cls
    def __init__(cls, name, bases, dict): 
        #override class
        super(PySimObject,cls).__init__(name, bases, dict)

