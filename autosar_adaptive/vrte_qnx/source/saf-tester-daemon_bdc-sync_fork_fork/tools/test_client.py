#********************************************************************************************************************
#*                                                                                                                  *
#* COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                *
#* The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
#* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
#* All rights reserved in the event of the grant of a patent, utility model or design.                              *
#*                                                                                                                  *
#********************************************************************************************************************

import socket
import sys

def show_program_usage():
	print('Usage: ' + sys.argv[0] + ' <IP-address_TED> <TCP/IP_port_of_TED>')

if len(sys.argv) == 3:
	try:
		socket.inet_aton(sys.argv[1])
	except:
		print('Error: ' + sys.argv[1] + ' is not a valid IP number')
		exit(1)
	serveraddress = sys.argv[1]
	try:
		serverport = int(sys.argv[2])
	except:
		print('Error: ' + sys.argv[2] + ' is not a valid TCP/IP port number')
		exit(1)
else:
	print('Error: Argument missing')
	show_program_usage()
	exit(1)

client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
client_socket.connect((serveraddress, serverport))

recieveStatus = False
connFailed = False
while 1:
	if recieveStatus == True:
		print("Receiving data ...")
		try:
			data = client_socket.recv(512)
		except:
			# No connected anymore
			connFailed = True
		print ("Data received (data =", data, ")")
	else:
		data = input("Send data (q/Q=quit r/R=close+reconnect)? ")
		try:
			if ((data == 'q') or (data == 'Q')):
				break
			elif ((data == 'r') or (data == 'R')):
				client_socket.close()
			else:
				print("Sending data ...")
				client_socket.send(bytes(data, 'ascii'))
				print("Data sent")
		except:
			# No connected anymore
			connFailed = True
	if connFailed:
		print("Try to re-connect ...")
		try:
			client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
			client_socket.connect((serveraddress, serverport))
			connFailed = False
		except:
			print("Re-connect failed")
			break
		recieveStatus = False
	else:
		# Toggle between receive and send
		recieveStatus = not recieveStatus
try:
	client_socket.close()
except:
	none

exit(0)
