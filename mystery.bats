setup() {
    load 'bats/bats-support/load'
    load 'bats/bats-assert/load'
}


# tests de cas d'utilisations corrects

@test "Test de ligne sans espaces" {
  run bash -c "echo 'ThisIsALineWithoutSpaces' | ./mystery"
  assert_success
  assert_output "ThisIsALineWithoutSpaces"
}

@test "Test de suppression d'espaces en tête" {
  run bash -c "echo '   This line has leading spaces.' | ./mystery"
  assert_success
  assert_output "This line has leading spaces."
}

@test "Test de suppression d'espaces en queue" {
  run bash -c "echo 'This line has trailing spaces.   ' | ./mystery"
  assert_success
  assert_output "This line has trailing spaces."
}

@test "Test de suppression d'espaces en tête et en queue" {
  run bash -c "echo '   This line has leading and trailing spaces.   ' | ./mystery"
  assert_success
  assert_output "This line has leading and trailing spaces."
}

@test "Test de suppression d'espaces en queue avec des tabulations" {
  run bash -c "echo 'Tabulations and spaces at the end:  	' | ./mystery"
  assert_success
  assert_output "Tabulations and spaces at the end:"
}

@test "Test de suppression d'espaces en tête et en queue avec des caractères spéciaux" {
  run bash -c "echo '   	Special characters and spaces at the beginning and end!  	' | ./mystery"
  assert_success
  assert_output "Special characters and spaces at the beginning and end!"
}


# tests de cas d'utilisations incorrects

@test "fichier vide" {
  run bash -c "echo '' | ./mystery"
  assert_success
  assert_output ""
}

@test "Test de suppression d'espaces en tête d'une ligne vide" {
  run bash -c "echo '     ' | ./mystery"
  assert_success
  assert_output ""
}

@test "Test de suppression d'espaces en queue d'une ligne vide" {
  run bash -c "echo '     ' | ./mystery"
  assert_success
  assert_output ""
}

@test "Test de suppression d'espaces en tête et en queue d'une ligne vide" {
  run bash -c "echo '     ' | ./mystery"
  assert_success
  assert_output ""
}


