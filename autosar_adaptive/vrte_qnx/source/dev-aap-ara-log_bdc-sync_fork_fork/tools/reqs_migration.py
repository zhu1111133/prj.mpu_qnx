# import json
import os
from shutil import copyfile
# ref: https://www.w3schools.com/python/python_classes.asp
# ref: https://thispointer.com/python-how-to-add-append-key-value-pairs-in-dictionary-using-dict-update/

#create verification creteria(vc) object
def create_vc_object(sws_id, vc_head, vc_text):
    vc_object = {sws_id: {
        "verify_header": vc_head,
        "verify_text": vc_text,
        "status": "accepted",
        "securityrelevant": "True",
        "reject_reason": "",
    }
    }
    return vc_object

#create compare-object
def create_compare_object():
    c_object = {
        "new_id": [],
        "need_4_accepted_id": [],
        "need_4_implemented_id": [],
        "need_4_verified_id": [],
        "need_4_obsolete_id": [],
        "need_4_rejected_id": []
    }
    return c_object

# get content
def get_line_content(line, key):
    if key in line:
        return line.replace(key, "").strip()
    else:
        return ""

#get fulline
def get_full_line(req_lines, text_idx):
    line_vc_text = ""
    while (req_lines[text_idx].strip()):
        line_vc_text += req_lines[text_idx]
        text_idx += 1

    # <Verification criteria text>
    return line_vc_text.strip()

# create json vc object
def create_vc_json(req_lines):
    # create json data
    json_data = {}

    # loop through text
    count = 0
    for line in req_lines:
        count += 1
        if (".. verify::" in line):

            # <VC Head>
            vc_head = get_line_content(line, ".. verify::")

            # <sws_id>
            sws_id = get_line_content(req_lines[count], ":id:")

            # combine lines between two empty lines
            # line_vc_text = ""
            line_vc_text_idx = count+2
            # while (req_lines[line_vc_text_idx].strip()):
            #     line_vc_text += req_lines[line_vc_text_idx]
            #     line_vc_text_idx += 1

            # # <Verification criteria text>
            # vc_text = line_vc_text.strip()
            vc_text = get_full_line(req_lines, line_vc_text_idx)

            vc_json_data = create_vc_object(sws_id, vc_head, vc_text)

            json_data[sws_id] = vc_json_data[sws_id]
    return json_data

def update_status_and_RR_and_SR(req_lines, json_data):

    # loop through text
    count = 0
    for line in req_lines:
        count += 1
        if ("   :status:" in line):

            # read in status
            status = get_line_content(line, "   :status:")

            # <read in ws_id
            sws_id = "VC_"+get_line_content(req_lines[count-2], ":id:")

            # read in securityrelevant
            reject_reason = ""
            securityrelevant = ""
            securityrelevant_idx = count + 1
            if (":reject_reason:" in req_lines[count]):
                reject_reason = get_line_content(req_lines[count], "   :reject_reason:")
                securityrelevant_idx = securityrelevant_idx + 1
            securityrelevant = get_line_content(req_lines[securityrelevant_idx], "   :securityrelevant:")

            # print("sws_id: ", sws_id)

            if (sws_id in json_data.keys()):
                json_data[sws_id]["status"] = status
                json_data[sws_id]["reject_reason"] = reject_reason
                json_data[sws_id]["securityrelevant"] = securityrelevant
            else:
                print("SWS_ID: ",sws_id, " doesn't have a status")
    return json_data

def print_data(json_data, name):
    full_file_name = "../docs/requirements/AUTOSAR_SWS_LogAndTrace/tmp_" + name
    # clear file to write into
    if os.path.isfile(full_file_name):
        os.remove(full_file_name)

    # loop through json data
    with open(full_file_name, 'w') as f:
        for sws_id in json_data.keys():
            line = "SWS_ID: "+ sws_id \
                    + "\n     ::verify: " + json_data[sws_id]["verify_header"]  \
                    + "\n     ::verify detail: " + json_data[sws_id]["verify_text"]   \
                    + "\n     ::status: " + json_data[sws_id]["status"]  \
                    + "\n     ::securityrelevant: " + json_data[sws_id]["securityrelevant"] \
                    + "\n     ::reject_reason: " + json_data[sws_id]["reject_reason"] + "\n"
            # write to file
            f.writelines(line)

def print_compare(compare_result):
    full_file_name = "../docs/requirements/AUTOSAR_SWS_LogAndTrace/tmp_cmp"
    # clear file to write into
    if os.path.isfile(full_file_name):
        os.remove(full_file_name)

    with open(full_file_name, 'w') as f:
        line = "new_id: " + ''.join(compare_result["new_id"])  \
                        + "\n---------------------------------------------------"   \
                        + "\nneed_4_accepted_id: " + ''.join(compare_result["need_4_accepted_id"])   \
                        + "\n---------------------------------------------------"   \
                        + "\nneed_4_implemented_id: " + ''.join(compare_result["need_4_implemented_id"])   \
                        + "\n---------------------------------------------------"   \
                        + "\nneed_4_verified_id: " + ''.join(compare_result["need_4_verified_id"])   \
                        + "\n---------------------------------------------------"   \
                        + "\nneed_4_obsolete_id: " + ''.join(compare_result["need_4_obsolete_id"])   \
                        + "\n---------------------------------------------------"   \
                        + "\nneed_4_rejected_id: " + ''.join(compare_result["need_4_rejected_id"]) + "\n"
        f.writelines(line)

def readRst(file_path):
    requirement_file = open(file_path, "r")
    req_lines = requirement_file.readlines()
    json_data = create_vc_json(req_lines)
    json_data = update_status_and_RR_and_SR(req_lines, json_data)
    requirement_file.close()
    return json_data

def migrate_verification(lines, migrate_sws_id_list, old_req_json_data):

    # loop through text
    count = 0
    for line in lines:
        count += 1
        if ".. verify::" in line:
            sws_id = get_line_content(lines[count], ":id:")

            if sws_id in migrate_sws_id_list:
                # print("Found!")
                # replace <VC Head>
                # print(lines[count-1])
                lines[count-1] = lines[count-1].replace("<VC Head>", old_req_json_data[sws_id]["verify_header"])
                # print(lines[count-1])

                # replace <Verification criteria text>
                # print(lines[count+2])
                lines[count+2] = lines[count+2].replace("<Verification criteria text>", old_req_json_data[sws_id]["verify_text"])
                # print(lines[count+2])
            # # DEBUG
            # else:
            #     print("verification NOT Found in old requirements !!!!!!!!!!!!! ", sws_id)
    return lines

def migrate_status(lines, migrate_sws_id_list, old_req_json_data):

    # loop through text
    count = 0
    # lines = requirement_file.readlines()
    for line in lines:
        count += 1
        if ".. sw_req::" in line:
            sws_id = "VC_" + get_line_content(lines[count], ":id:")

            if sws_id in migrate_sws_id_list:
                # print("Found!")
                # replace <VC Head>
                # print(lines[count+1])
                lines[count+1] = lines[count+1].replace("new/changed", old_req_json_data[sws_id]["status"])
                # print(lines[count+1])
            # # DEBUG
            # else:
            #     print("Status NOT Found in old requirements !!!!!!!!!!!!! ", sws_id)
    return lines

def migrate_security_relevant(lines, migrate_sws_id_list, old_req_json_data):

    # loop through text
    count = 0
    # lines = requirement_file.readlines()
    for line in lines:
        count += 1
        if ".. sw_req::" in line:
            sws_id = "VC_" + get_line_content(lines[count], ":id:")
            sec_relv_pattern = "   :securityrelevant: "

            if sws_id in migrate_sws_id_list and old_req_json_data[sws_id]["securityrelevant"] != "":
                # print("Found!")
                # replace old security relevant value
                sec_relv_pattern = sec_relv_pattern + old_req_json_data[sws_id]["securityrelevant"] + "\n"
            # # DEBUG
            else:
                # print("Status NOT Found in old requirements !!!!!!!!!!!!! ", sws_id, ",security relevant is set to default value.")
                # default security relevant value
                sec_relv_pattern = sec_relv_pattern + "False\n"

            # append security relevant
            lines.insert(count+3, sec_relv_pattern)
            # count = count + 1
    return lines

def migrate_reject_reason(lines, reject_obsolete_sws_id_list, old_req_json_data):

    # loop through text
    count = 0
    # lines = requirement_file.readlines()
    for line in lines:
        count += 1
        if ".. sw_req::" in line:
            sws_id = "VC_" + get_line_content(lines[count], ":id:")
            rjct_pattern = "   :reject_reason: "

            if sws_id in reject_obsolete_sws_id_list:
                # print("Found!")
                # replace reject reason
                # print(lines[count+2])
                rjct_pattern = rjct_pattern + old_req_json_data[sws_id]["reject_reason"] + "\n"
                # append security relevant
                lines.insert(count+2, rjct_pattern)
                # print(lines[count+2])
    return lines

def update_status_to_accepted(lines, migrate_sws_id_list, old_req_json_data):
    # loop through text
    count = 0
    for line in lines:
        if ":status: new/changed" in line:
            # print(lines[count-1])
            # print(lines[count])
            lines[count] = lines[count].replace("new/changed", "accepted")
            # print(lines[count])
        count += 1
    return lines

def create_updated_requirement(lines, new_rst_path_updated):
    if os.path.isfile(new_rst_path_updated):
        os.remove(new_rst_path_updated)
    with open(new_rst_path_updated, 'w') as f:
        f.writelines(lines)

def migrate(new_rst_path, compare_result, old_req_json_data):
    # create a list of sws_id to update status and verification
    reject_obsolete_sws_id_list = compare_result["need_4_obsolete_id"] + compare_result["need_4_rejected_id"]
    migrate_sws_id_list = compare_result["need_4_accepted_id"] + compare_result["need_4_implemented_id"] \
                                + compare_result["need_4_verified_id"] + reject_obsolete_sws_id_list

    # read line from new req
    read_file = open(new_rst_path, "r")
    lines = read_file.readlines()

    # migrate verification, status and finally update all new/change to accepted
    lines = migrate_verification(lines, migrate_sws_id_list, old_req_json_data)
    lines = migrate_status(lines, migrate_sws_id_list, old_req_json_data)
    lines = migrate_security_relevant(lines, migrate_sws_id_list, old_req_json_data)
    lines = migrate_reject_reason(lines, reject_obsolete_sws_id_list, old_req_json_data)
    lines = update_status_to_accepted(lines, migrate_sws_id_list, old_req_json_data) # migrating remaining sws_id to accepted

    new_rst_path_updated = new_rst_path + "_v2"
    # create an updated req file
    create_updated_requirement(lines, new_rst_path_updated)

def compare_json(new_req_json_data, old_req_json_data):
    # create data structure of comparing
    compare_result = create_compare_object()
    for sws_id in new_req_json_data.keys():
        if sws_id in old_req_json_data.keys():
            if old_req_json_data[sws_id]["status"] == "accepted":
                compare_result["need_4_accepted_id"].append(sws_id)
            elif old_req_json_data[sws_id]["status"] == "implemented":
                compare_result["need_4_implemented_id"].append(sws_id)
            elif old_req_json_data[sws_id]["status"] == "verified":
                compare_result["need_4_verified_id"].append(sws_id)
            elif old_req_json_data[sws_id]["status"] == "obsolete":
                compare_result["need_4_obsolete_id"].append(sws_id)
            elif old_req_json_data[sws_id]["status"] == "rejected":
                compare_result["need_4_rejected_id"].append(sws_id)
            else:
                print("This shouldn't happen in compare_json: status undefined ",sws_id)
        else:
            compare_result["new_id"].append(sws_id)
    return compare_result

# rst_folder = "rst-log"
rst_folder = "rst-time"
def main():
    # old_rst_path = "../../dev-aap-ara-log/docs/requirements/AUTOSAR_SWS_LogAndTrace/AUTOSAR_SWS_LogAndTrace.rst" # TODO: no ~ or $HOME
    # read .rst to into data structure: sws_id {verify_header, verify_text, status}
    old_rst_path = "../docs/requirements/AUTOSAR_SWS_LogAndTrace/AUTOSAR_SWS_LogAndTrace_old.rst"    # update to rst old path
    old_req_json_data = readRst(old_rst_path)

    new_rst_path = "../docs/requirements/AUTOSAR_SWS_LogAndTrace/AUTOSAR_SWS_LogAndTrace_new.rst"    # update to rst new path
    new_req_json_data = readRst(new_rst_path)

    # print sws_dictionary: export read data into 2 files
    print_data(old_req_json_data, "2021")   # optional
    print_data(new_req_json_data, "2022")   # optional

    # classify: accepted, implemented, verified
    compare_result = compare_json(new_req_json_data, old_req_json_data)
    print_compare(compare_result)   # optional

    # action:
    # ++ update verifify: header + text
    # ++ update status
    # ++ update status to accepted
    migrate(new_rst_path, compare_result, old_req_json_data)


if __name__ == "__main__":
    main()
