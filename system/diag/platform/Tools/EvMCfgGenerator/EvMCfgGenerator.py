import os
import logging
import RequirementPerse
import CodeGen

def log_init(logger):
    logger.setLevel(logging.DEBUG)
    # logger.basicConfig(encoding='utf-8')

    file_handler = logging.FileHandler('log.txt', mode='w', encoding='utf-8')
    file_handler.setLevel(logging.DEBUG)

    stream_handler = logging.StreamHandler()
    stream_handler.setLevel(logging.DEBUG)

    formatter = logging.Formatter('%(asctime)s.%(msecs)03d %(levelname)s\t [%(filename)s:%(lineno)d] %(message)s')
    file_handler.setFormatter(formatter)
    stream_handler.setFormatter(formatter)

    logger.addHandler(file_handler)
    logger.addHandler(stream_handler)

if __name__ == "__main__":
    logger = logging.getLogger()
    log_init(logger)
    # logger.debug('this is a debug log')
    # logger.info("hello world")

    current_path = os.path.split(os.path.realpath(__file__))[0] + '/'
    config = RequirementPerse.RequirementPerse(current_path, logger)
    config.parse_config()
    gen = CodeGen.CodeGen(current_path, logger)
    gen.gen()
