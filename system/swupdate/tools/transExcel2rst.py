#/usr/bin/python3
import pandas as pd
df = pd.read_excel(io="docs/requirements/Wave3requirement.xlsx")

columns = df.columns.values.tolist() ### 获取excel 表头 ，第一行
for idx, row in df.iterrows(): ### 迭代数据 以键值对的形式 获取 每行的数据
    d_row = {}
    for column in columns:
        d_row[column] = row[column]
        if column =='output_date':
            s = str(row[column])
            d_row[column] = s[:4]+'-'+s[4:6] + '-'+s[6:]
        else:
            d_row[column] = row[column]

    print("+{0:-<50}+{1:-<1800}+".format("",""))

    print("|{0:<50}|{1:<1800}|".format("Software Requirement",d_row["Software Requirement"]))
    print("+{0:=<50}+{1:=<1800}+".format("",""))
    print("|{0:<50}|{1:<1800}|".format("Type",d_row["Type"]))
    print("+{0:-<50}+{1:-<1800}+".format("",""))
    print("|{0:<50}|{1:<1800}|".format("Description",d_row["Description"].replace("\n","")))
    print("+{0:-<50}+{1:-<1800}+".format("",""))
    print("|{0:<50}|{1:<1800}|".format("Customer Spec Identifier",d_row["Customer Spec Identifier"]))
    print("+{0:-<50}+{1:-<1800}+".format("",""))

    print("\n")




