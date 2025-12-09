from setuptools import setup, find_packages
import os
from glob import glob

package_name = 'py_as1'

setup(
    name=package_name,
    version='0.0.0',
    packages=find_packages(include=['py_as1']),
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='your_name',
    maintainer_email='your_email@example.com',
    description='A simple ROS 2 Python package for turtle spawn',
    license='Apache-2.0',
    data_files=[
        ('share/ament_index/resource_index/packages', ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
    ],
    entry_points={
        'console_scripts': [
            'turtle_spawn = py_as1.turtle_spawn:main',
            'first_node_interface = py_as1.first_node_interface:main',
            'second_node_control = py_as1.secondNodeBasicTurtlesControl:main',
            'rotation_node = py_as1.rotation:main',
        ],
    },
)
