# import pandas as pd
# import os
# os.chdir("C:/python/pandas_tutorial")  # 设置工作目录为你的代码所在文件夹

# # 获取当前脚本所在路径
# base_path = os.path.dirname(__file__)
# file_path = os.path.join(base_path, "students.csv")

# df = pd.read_csv(file_path, encoding="gbk")
# print("读取的数据：")
# print(df.head())

# # 保存数据到新的 CSV 文件
# df.to_csv("students_output.csv", index=False, encoding='gbk')
# print("数据已保存到 students_output.csv 文件")
# import os
# print(os.getcwd())



# import pandas as pd
# import os

# # 设置当前目录为代码所在位置
# os.chdir("C:/python/pandas_tutorial")

# # 读取 CSV 文件
# df = pd.read_csv("students.csv", encoding="gbk")

# # 显示前几行
# print("读取的数据：")
# print(df.head())

# # 保存为新文件
# df.to_csv("students_output.csv", index=False, encoding="gbk")



import pandas as pd

df = pd.read_csv("students.csv", encoding="gbk")

print(df.head())  # 查看前几行（默认前5）
print(df.tail(2)) # 查看最后2行
print(df.shape)   # 查看数据的行列数 (几行几列)
print(df.columns) # 所有列名


