import pandas as pd

INPUT_FILE = 'res/someip_json_parameter_list_v46_404_review.xlsx'
OUTPUT_FILE = 'res.csv'

data: pd.DataFrame = pd.read_excel(INPUT_FILE, sheet_name='json_list')


def wrap_text(text: str):
    if text is None:
        return ''
    if len(text) == 0:
        return text
    words: list = text.split(' ')
    cc: int = 0
    res: str = ''
    for word in words:
        if cc:
            if cc + len(word) < 40:
                res += f' {word}'
                cc += len(word) + 1
            else:
                res += f'|{word}'
                cc = len(word)
        else:
            res += word
            cc = len(word)
    return res.strip()


data.drop(columns=data.columns[0], axis=1, inplace=True)
data.fillna('', inplace=True)
print(data)
data.columns = range(data.shape[1])
data[1] = data[1] + \
          (' ' + data[2]) + \
          (' ' + data[3]) + \
          (' ' + data[4]) + \
          (' ' + data[5]) + \
          (' ' + data[6]) + \
          (' ' + data[7]) + \
          (' ' + data[8]) + \
          (' ' + data[9])

data.drop(columns=data.columns[2:10], axis=1, inplace=True)
data[14] = data[14].apply(wrap_text)
data[15] = data[15].apply(wrap_text)
data[23] = data[23].apply(wrap_text)
data[24] = data[24].apply(wrap_text)
data[26] = data[26].apply(wrap_text)
data[27] = data[27].apply(wrap_text)
data[28] = data[28].apply(wrap_text)

data.to_csv(OUTPUT_FILE, index=False, header=False)
