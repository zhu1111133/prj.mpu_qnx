#!/usr/bin/env python3
"""
Script to copy C/C++ source files while preserving directory structure
and safely handling symlinks to avoid infinite loops.
"""

import os
import shutil
import argparse
from pathlib import Path
import logging

def setup_logging():
    """Set up logging to track the copy process."""
    logging.basicConfig(
        level=logging.INFO,
        format='%(asctime)s - %(levelname)s - %(message)s',
        handlers=[
            logging.FileHandler('file_copy.log'),
            logging.StreamHandler()
        ]
    )
    return logging.getLogger(__name__)

def is_source_file(file_path):
    """Check if file has C/C++ extension."""
    cpp_extensions = {'.c', '.cpp', '.cc', '.cxx', '.c++', '.h', '.hpp', '.hh', '.hxx', '.h++'}
    return file_path.suffix.lower() in cpp_extensions

def copy_source_files(source_dir, target_dir, logger, visited_paths=None):
    """
    Recursively copy C/C++ files while preserving directory structure.
    
    Args:
        source_dir: Source directory path
        target_dir: Target directory path  
        logger: Logger instance
        visited_paths: Set of visited paths to detect symlink cycles
    """
    if visited_paths is None:
        visited_paths = set()
    
    source_path = Path(source_dir).resolve()
    target_path = Path(target_dir)
    
    # Check for symlink cycles
    if str(source_path) in visited_paths:
        logger.warning(f"Skipping symlink cycle detected at: {source_path}")
        return
    
    visited_paths.add(str(source_path))
    
    try:
        # Create target directory if it doesn't exist
        target_path.mkdir(parents=True, exist_ok=True)
        
        # Iterate through items in source directory
        for item in source_path.iterdir():
            try:
                item_target = target_path / item.name
                
                if item.is_file() and not item.is_symlink():
                    # Copy regular C/C++ files
                    if is_source_file(item):
                        logger.info(f"Copying file: {item} -> {item_target}")
                        shutil.copy2(item, item_target)
                        
                elif item.is_dir():
                    # Handle directories
                    if item.is_symlink():
                        # Resolve symlink target
                        try:
                            real_path = item.resolve()
                            if str(real_path) in visited_paths:
                                logger.warning(f"Skipping symlinked directory (cycle): {item}")
                                continue
                            logger.info(f"Following symlinked directory: {item} -> {real_path}")
                        except (OSError, RuntimeError) as e:
                            logger.warning(f"Cannot resolve symlink {item}: {e}")
                            continue
                    
                    # Recursively copy directory contents
                    copy_source_files(item, item_target, logger, visited_paths.copy())
                    
                elif item.is_symlink():
                    # Handle symlinked files
                    try:
                        if item.exists() and is_source_file(item):
                            logger.info(f"Copying symlinked file: {item} -> {item_target}")
                            # Copy the actual file content, not the symlink
                            shutil.copy2(item, item_target)
                    except (OSError, RuntimeError) as e:
                        logger.warning(f"Cannot copy symlinked file {item}: {e}")
                        
            except (PermissionError, OSError) as e:
                logger.error(f"Error processing {item}: {e}")
                continue
                
    except (PermissionError, OSError) as e:
        logger.error(f"Error accessing directory {source_path}: {e}")
    finally:
        # Remove current path from visited set when backing out
        visited_paths.discard(str(source_path))

def main():
    """Main function to parse arguments and start the copy process."""
    parser = argparse.ArgumentParser(
        description="Copy C/C++ files preserving directory structure"
    )
    parser.add_argument(
        "-s", "--source", 
        help="Source directory containing C/C++ files"
    )
    parser.add_argument(
        "-t", "--target_dir", 
        default="oss", 
        help="Target directory name (default: oss)"
    )

    
    args = parser.parse_args()
    
    # Set up logging
    logger = setup_logging()
    
    source_dir = Path(args.source)
    target_dir = Path(args.target_dir)
    
    # Validate source directory
    if not source_dir.exists():
        logger.error(f"Source directory does not exist: {source_dir}")
        return 1
    
    if not source_dir.is_dir():
        logger.error(f"Source path is not a directory: {source_dir}")
        return 1
    
    # Warn if target directory exists
    if target_dir.exists():
        response = input(f"Target directory '{target_dir}' exists. Continue? (y/N): ")
        if response.lower() != 'y':
            logger.info("Operation cancelled by user.")
            return 0
    
    logger.info(f"Starting copy from '{source_dir}' to '{target_dir}'")
    logger.info("Supported extensions: .c, .cpp, .cc, .cxx, .c++, .h, .hpp, .hh, .hxx, .h++")
    
    copy_source_files(source_dir, target_dir, logger)

if __name__ == "__main__":
    exit(main())