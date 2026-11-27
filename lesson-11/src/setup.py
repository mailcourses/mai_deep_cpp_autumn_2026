#! /usr/bin/env python3

from setuptools import setup, Extension

def main():
    setup(name="cutils",
          version="0.1",
          description="Test description",
          ext_modules=[Extension("cutils", ["cutils.cpp"])]
    )

if __name__ == "__main__":
    main()
