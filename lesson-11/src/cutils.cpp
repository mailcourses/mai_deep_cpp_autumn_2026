#include <iostream>
#include <Python.h>

PyObject* cutils_sum(PyObject* self, PyObject* args)
{
    PyObject* py_list;
    size_t list_size;
    if (!PyArgs_ParseTuple(args, "Ol", py_list, &list_size))
    {
        std::cerr << "Failed to parse arguments" << std::endl;
        PyErr_Format(PyExc_TypeError, "Expected object and long");
        return nullptr;
    }
    size_t len = PyList_Size(py_list);
    int64_t res = 0;
    for (size_t i = 0; i < list_size && i < len; ++i)
    {
        PyObject* tmp = PyList_GetItem(py_list, i);
        res += PyLong_AsLong(tmp);
    }
    return Py_BuildValue("l", res);
}

static PyMethodDef cutilsMethods[] = {
    {"sum", cutils_sum, METH_VARARGS, "Функция, считающая сумму первых n элементов списка"},
    {nullptr, nullptr, METH_VARARGS, nullptr}
};

static struct PyModuleDef cutilsModule = {
    PyModuleDef_HEAD_INIT,
    "cutils",
    "Тестовый модуль для демонстрации работы C API",
    -1,
    cutilsMethods
};

PyMODINIT_Func PyInit_sample(void) {
    return PyModule_Create( &cutilsModule );
}
