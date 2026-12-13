import serial
import requests
import time

# ==========================================
# SETTINGS
# ==========================================

SERIAL_PORT = "COM5"

GOOGLE_SCRIPT_URL = "https://script.google.com/macros/s/AKfycbxXH6p3gHE8e2WKS0gXdb0LRvCZNX1Gc4clHF9_sVV-o-Lb44v0QW8pSYVuyLZM6IJLJQ/exec"


# ==========================================
# CONNECT TO ARDUINO
# ==========================================

try:
    arduino = serial.Serial(
        SERIAL_PORT,
        9600,
        timeout=1
    )

    time.sleep(2)

    print("======================================")
    print("       RFID ATTENDANCE SYSTEM")
    print("======================================")
    print("Arduino connected!")
    print("Waiting for RFID card...")
    print()

except Exception as e:

    print("Arduino connection failed!")
    print(e)
    print("Check your COM port.")
    exit()


# ==========================================
# MAIN LOOP
# ==========================================

uid = ""
name = ""

while True:

    try:

        line = arduino.readline().decode(
            "utf-8",
            errors="ignore"
        ).strip()

        # ==================================
        # CARD UID
        # ==================================

        if line.startswith("Card UID:"):

            uid = line.replace(
                "Card UID:",
                ""
            ).strip().upper()

            print("--------------------------------------")
            print("Card UID:", uid)


        # ==================================
        # STUDENT FOUND
        # ==================================

        elif line.startswith("STUDENT:"):

            name = line.replace(
                "STUDENT:",
                ""
            ).strip()

            print("Student:", name)
            print("Checking Google Sheets...")


            # ==================================
            # SEND REQUEST TO GOOGLE
            # ==================================

            try:

                params = {
                    "name": name,
                    "uid": uid,
                    "status": "PRESENT"
                }

                response = requests.get(
                    GOOGLE_SCRIPT_URL,
                    params=params,
                    timeout=10
                )


                # Show raw response
                print("Google response:")
                print(response.text)


                # ==================================
                # CONVERT RESPONSE TO JSON
                # ==================================

                result = response.json()

                google_status = result.get("result", "")


                # ==================================
                # PRESENT
                # ==================================

                if google_status == "PRESENT":

                    print()
                    print(">>> PRESENT")
                    print("Attendance recorded.")
                    print()

                    # Tell Arduino
                    arduino.write(
                        b"PRESENT\n"
                    )

                    arduino.flush()


                # ==================================
                # ALREADY MARKED
                # ==================================

                elif google_status == "ALREADY_MARKED":

                    print()
                    print(">>> ALREADY MARKED")
                    print("Attendance was already recorded today.")
                    print("No new row added.")
                    print()

                    # Tell Arduino
                    arduino.write(
                        b"ALREADY_MARKED\n"
                    )

                    arduino.flush()


                # ==================================
                # UNKNOWN RESPONSE
                # ==================================

                else:

                    print()
                    print(">>> UNKNOWN GOOGLE RESPONSE")
                    print(result)
                    print()


            except requests.exceptions.RequestException as e:

                print()
                print("Google Sheets connection error:")
                print(e)
                print()


            except ValueError:

                print()
                print("Google Sheets did not return JSON.")
                print(response.text)
                print()


        # ==================================
        # UNKNOWN CARD
        # ==================================

        elif line == "UNKNOWN CARD":

            print()
            print(">>> UNKNOWN CARD")
            print("Attendance NOT recorded.")
            print()


        # ==================================
        # WAITING FOR GOOGLE
        # ==================================

        elif line == "WAITING_FOR_STATUS":

            print("Checking today's attendance...")


    except KeyboardInterrupt:

        print()
        print("Stopping system...")

        arduino.close()

        break


    except Exception as e:

        print()
        print("Error:")
        print(e)