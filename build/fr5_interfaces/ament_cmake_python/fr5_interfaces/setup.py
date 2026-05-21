from setuptools import find_packages
from setuptools import setup

setup(
    name='fr5_interfaces',
    version='0.1.0',
    packages=find_packages(
        include=('fr5_interfaces', 'fr5_interfaces.*')),
)
