#!/usr/bin/env python

class tarstype:
    @staticmethod
    def mapclass(ktype, vtype):
        class mapklass(dict): 
            def size(self): return len(self);
        setattr(mapklass, '__tars_index__', 8);
        setattr(mapklass, '__tars_class__', "map<" + ktype.__tars_class__ + "," + vtype.__tars_class__ + ">");
        setattr(mapklass, 'ktype', ktype);
        setattr(mapklass, 'vtype', vtype);
        return mapklass;

    @staticmethod
    def vectorclass(vtype):
        class klass(list):
            def size(self): return len(self);
        setattr(klass, '__tars_index__', 9);
        setattr(klass, '__tars_class__', "list<" + vtype.__tars_class__ + ">");
        setattr(klass, 'vtype', vtype);
        return klass;

    class boolean   :
        __tars_index__ = 999;
        __tars_class__ = "bool";

        def __init__(self):
            self.value = False

    class int8      :
        __tars_index__ = 0;
        __tars_class__ = "char";

        def __init__(self):
            self.value = 0

    class uint8     :
        __tars_index__ = 1;
        __tars_class__ = "short";

        def __init__(self):
            self.value = 0

    class int16     :
        __tars_index__ = 1;
        __tars_class__ = "short";

        def __init__(self):
            self.value = 0

    class uint16    :
        __tars_index__ = 2;
        __tars_class__ = "int32";

        def __init__(self):
            self.value = 0

    class int32     :
        __tars_index__ = 2;
        __tars_class__ = "int32";

        def __init__(self):
            self.value = 0

    class uint32    :
        __tars_index__ = 3;
        __tars_class__ = "int64";

        def __init__(self):
            self.value = 0

    class int64     :
        __tars_index__ = 3;
        __tars_class__ = "int64";

        def __init__(self):
            self.value = 0

    class float     :
        __tars_index__ = 4;
        __tars_class__ = "float";

        def __init__(self):
            self.value = 0.0

    class double    :
        __tars_index__ = 5;
        __tars_class__ = "double";

        def __init__(self):
            self.value = 0.0

    class bytes     :
        __tars_index__ = 13;
        __tars_class__ = "list<char>";

        def __init__(self):
            self.value = bytes()

    class string    :
        __tars_index__ = 67;
        __tars_class__ = "string";

        def __init__(self):
            self.value = ""

    class struct    :
        __tars_index__ = 1011;




