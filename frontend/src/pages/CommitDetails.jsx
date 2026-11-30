import { useState, useEffect } from "react";
import { useParams, useNavigate } from "react-router-dom";

import Header from "../components/Header";
import SideBar from "../components/SideBar";

function CommitDetails() {

    const { hash } = useParams();

    const navigate = useNavigate();

    const [commit, setCommit] = useState(null);

    const [loading, setLoading] = useState(true);

    const [error, setError] = useState("");


    // Fetch individual commit details
    const fetchCommit = async () => {

        try {

            setLoading(true);
            setError("");

            const response = await fetch(`/api/commit/${hash}`);

            const data = await response.json();

            if (!response.ok) {
                throw new Error(
                    data.message || "Unable to fetch commit details"
                );
            }

            setCommit(data.commit);

        }
        catch (err) {

            setError(err.message);

        }
        finally {

            setLoading(false);

        }

    };


    useEffect(() => {

        fetchCommit();

    }, [hash]);


    return (

        <div className="app">

            <Header />

            <div className="main-layout">

                <SideBar />

                <main className="content">

                    <button onClick={() => navigate("/repo/commits")}>
                        Back to Commits
                    </button>


                    {loading && (
                        <p>Loading commit details...</p>
                    )}


                    {error && (

                        <div>

                            <p>Error: {error}</p>

                            <button onClick={fetchCommit}>
                                Retry
                            </button>

                        </div>

                    )}


                    {!loading && !error && commit && (

                        <div className="commit-details">

                            <h2>Commit Details</h2>

                            <section className="changes-section">

                                <h3>Commit Information</h3>

                                <p>
                                    <strong>Message:</strong>{" "}
                                    {commit.message}
                                </p>

                                <p>
                                    <strong>Commit Hash:</strong>{" "}
                                    {commit.hash}
                                </p>

                                <p>
                                    <strong>Parent Hash:</strong>{" "}
                                    {commit.parentHash || "Initial Commit"}
                                </p>

                                <p>
                                    <strong>Tree Hash:</strong>{" "}
                                    {commit.treeHash}
                                </p>

                                <p>
                                    <strong>Timestamp:</strong>{" "}
                                    {commit.timestamp}
                                </p>

                            </section>


                            <section className="changes-section">

                                <h3>
                                    Files in this Commit ({commit.files.length})
                                </h3>

                                {commit.files.length === 0 ? (

                                    <p>No files found in this commit.</p>

                                ) : (

                                    commit.files.map((file, index) => (

                                        <div
                                            key={`${file.path}-${index}`}
                                            className="commit-file"
                                        >

                                            <p>
                                                <strong>File:</strong>{" "}
                                                {file.path}
                                            </p>

                                            <p>
                                                <strong>Type:</strong>{" "}
                                                {file.type}
                                            </p>

                                            <p>
                                                <strong>Blob Hash:</strong>{" "}
                                                {file.hash}
                                            </p>

                                            <hr />

                                        </div>

                                    ))

                                )}

                            </section>

                        </div>

                    )}

                </main>

            </div>

        </div>

    );

}

export default CommitDetails;